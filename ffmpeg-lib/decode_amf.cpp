//
// Пример HW-декодирования H.264/HEVC на AMD GPU через AMF (AMD Media Framework).
//
// Работает так же, как CUDA-пример decode.cpp, только:
//   * device type = "amf"
//   * hw_pix_fmt  = AV_PIX_FMT_AMF_SURFACE
//   * decoder     = h264_amf (или hevc_amf)
//
// Запуск:
//   ./decode_amf <input.h264|input.mp4> <output-prefix>
//
// AMF-драйвер должен быть установлен на системе (входит в AMD driver SDK /
// стандартный драйвер AMD на Linux). Сам conan-рецепт amf — header-only,
// линкуется к системной libamfcore.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
// FFmpeg 9.0+ не включает extern "C" в headers — символы mangle'ятся
// при C++ компиляции. Оборачиваем в extern "C" вручную.
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/error.h>
#include <libavutil/hwcontext.h>
#include <libavutil/imgutils.h>
}
#include <spdlog/spdlog.h>

// ---------------------------------------------------------------------------
// Обёртка для av_err2str — макрос возвращает временный char[],
// spdlog::fmt нельзя передавать по указателю на временный объект.
// ---------------------------------------------------------------------------
static std::string av_err_str(int errnum) {
    char buf[AV_ERROR_MAX_STRING_SIZE];
    av_make_error_string(buf, AV_ERROR_MAX_STRING_SIZE, errnum);
    return buf;
}

// ---------------------------------------------------------------------------
// Сохранить кадр в PGM (только Y-плоскость, чтобы пример оставался простым).
// Внимание: при 10-bit AMF (P010) Y-плоскость будет 16-bit, PGM (8-bit) — битый.
// Для примера это ок, для прода — нужна sws_scale в YUV420P/GRAY8.
// ---------------------------------------------------------------------------
static void pgm_save(const uint8_t *buf, int wrap, int xsize, int ysize,
                     const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        spdlog::error("could not open {} for writing", filename);
        return;
    }
    fprintf(f, "P5\n%d %d\n255\n", xsize, ysize);
    for (int i = 0; i < ysize; i++)
        fwrite(buf + i * wrap, 1, xsize, f);
    fclose(f);
}

// ---------------------------------------------------------------------------
// Перенести кадр с GPU (AMF) в CPU при необходимости, сохранить в PGM.
// Возвращает 0 на успех, AVERROR на ошибку.
// ---------------------------------------------------------------------------
static int process_frame(const char *outfilename, AVFrame *frame,
                         AVFrame *sw_frame, int *frame_count) {
    AVFrame *out = frame;

    // Если кадр на GPU (AMF) — копируем в CPU-память.
    // av_hwframe_transfer_data сам заполняет sw_frame->format/width/height.
    if (frame->format == AV_PIX_FMT_AMF_SURFACE) {
        int ret = av_hwframe_transfer_data(sw_frame, frame, 0);
        if (ret < 0) {
            spdlog::error("D2H transfer failed: {}", av_err_str(ret));
            return ret;
        }
        out = sw_frame;

        // При 10-bit AMF (P010) PGM (8-bit) будет битый — пропускаем кадр
        if (out->format != AV_PIX_FMT_NV12 && out->format != AV_PIX_FMT_YUV420P) {
            spdlog::warn("Skipping frame {}: unsupported format {}", *frame_count,
                         av_get_pix_fmt_name((AVPixelFormat)out->format));
            (*frame_count)++;
            return 0;
        }
    }

    char buf[1024];
    snprintf(buf, sizeof(buf), "%s-%04d.pgm", outfilename, *frame_count);
    pgm_save(out->data[0], out->linesize[0], out->width, out->height, buf);
    (*frame_count)++;
    return 0;
}

// ---------------------------------------------------------------------------
// Callback: FFmpeg спрашивает, какой HW pix fmt выбрать
// ---------------------------------------------------------------------------
static enum AVPixelFormat get_hw_format(AVCodecContext *ctx,
                                        const enum AVPixelFormat *pix_fmts) {
    (void)ctx;
    for (const enum AVPixelFormat *p = pix_fmts; *p != AV_PIX_FMT_NONE; p++) {
        if (*p == AV_PIX_FMT_AMF_SURFACE)
            return *p;
    }
    spdlog::error("Failed to get HW surface format (AMF)");
    return AV_PIX_FMT_NONE;
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(int argc, char **argv) {
    if (argc <= 2) {
        fprintf(stderr,
                "Usage: %s <input file> <output file prefix>\n"
                "  input:  .h264 / .hevc / .mp4\n"
                "  output: prefix, will be written as prefix-0000.pgm etc.\n",
                argv[0]);
        return 1;
    }
    const char *filename = argv[1];
    const char *outfilename = argv[2];

    av_log_set_level(AV_LOG_ERROR);  // не заспамливать stderr ffmpeg-логами

    // ------------------------------------------------------------------
    // 1. Открываем файл и находим видео-стрим
    // ------------------------------------------------------------------
    AVFormatContext *fmt_ctx = NULL;
    if (avformat_open_input(&fmt_ctx, filename, NULL, NULL) < 0) {
        spdlog::error("Could not open {}", filename);
        return 1;
    }
    if (avformat_find_stream_info(fmt_ctx, NULL) < 0) {
        spdlog::error("Could not find stream info in {}", filename);
        avformat_close_input(&fmt_ctx);
        return 1;
    }

    int video_stream = -1;
    const AVCodec *codec = NULL;
    int ret = av_find_best_stream(fmt_ctx, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
    if (ret < 0) {
        spdlog::error("No video stream found");
        avformat_close_input(&fmt_ctx);
        return 1;
    }
    video_stream = ret;
    AVStream *video = fmt_ctx->streams[video_stream];

    // ------------------------------------------------------------------
    // 2. AMF-устройство
    // ------------------------------------------------------------------
    enum AVHWDeviceType amf_type = av_hwdevice_find_type_by_name("amf");
    if (amf_type == AV_HWDEVICE_TYPE_NONE) {
        spdlog::error("AMF device type is not available. "
                      "Check that AMD driver is installed and ffmpeg is built with --enable-amf.");
        avformat_close_input(&fmt_ctx);
        return 1;
    }

    // ------------------------------------------------------------------
    // 3. Контекст декодера (h264 / hevc via AMF)
    // ------------------------------------------------------------------
    AVCodecContext *c = avcodec_alloc_context3(codec);
    if (!c) {
        spdlog::error("Could not allocate codec context");
        avformat_close_input(&fmt_ctx);
        return 1;
    }

    AVBufferRef *hw_device_ctx = NULL;
    ret = av_hwdevice_ctx_create(&hw_device_ctx, amf_type, NULL, NULL, 0);
    if (ret < 0) {
        spdlog::error("Failed to create AMF HW device: {}", av_err_str(ret));
        avcodec_free_context(&c);
        avformat_close_input(&fmt_ctx);
        return 1;
    }
    c->hw_device_ctx = av_buffer_ref(hw_device_ctx);
    c->get_format = get_hw_format;

    if (avcodec_parameters_to_context(c, video->codecpar) < 0) {
        spdlog::error("Failed to copy codec parameters");
        avcodec_free_context(&c);
        av_buffer_unref(&hw_device_ctx);
        avformat_close_input(&fmt_ctx);
        return 1;
    }

    if (avcodec_open2(c, codec, NULL) < 0) {
        spdlog::error("Failed to open AMF codec '{}'", codec->name);
        avcodec_free_context(&c);
        av_buffer_unref(&hw_device_ctx);
        avformat_close_input(&fmt_ctx);
        return 1;
    }
    spdlog::info("Using AMF decoder: {}", codec->name);

    // Sanity check: после open2 у AMF-декодера должен быть hw_frames_ctx
    if (c->hw_frames_ctx) {
        const AVHWFramesContext *frames_ctx =
            (const AVHWFramesContext *)c->hw_frames_ctx->data;
        if (frames_ctx && frames_ctx->format != AV_PIX_FMT_AMF_SURFACE) {
            spdlog::warn("hw_frames_ctx->format is not AMF (got {}), "
                         "decoder may fall back to SW",
                         av_get_pix_fmt_name(frames_ctx->format));
        }
    }

    // ------------------------------------------------------------------
    // 4. Читаем пакеты и декодируем
    // ------------------------------------------------------------------
    AVPacket *pkt = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    AVFrame *sw_frame = av_frame_alloc();
    int frame_count = 0;
    int exit_code = 0;

    while (true) {
        ret = av_read_frame(fmt_ctx, pkt);
        if (ret < 0) {
            if (ret != AVERROR_EOF)
                spdlog::error("av_read_frame failed: {}", av_err_str(ret));
            break;
        }
        if (pkt->stream_index == video_stream) {
            // Перед send — выкачать готовые кадры, чтобы избежать EAGAIN
            while ((ret = avcodec_receive_frame(c, frame)) == 0) {
                if (process_frame(outfilename, frame, sw_frame, &frame_count) < 0) {
                    exit_code = 1;
                    goto cleanup;
                }
            }
            if (ret < 0 && ret != AVERROR(EAGAIN) && ret != AVERROR_EOF) {
                spdlog::error("receive_frame failed: {}", av_err_str(ret));
                exit_code = 1;
                goto cleanup;
            }

            ret = avcodec_send_packet(c, pkt);
            if (ret < 0) {
                spdlog::error("send_packet failed: {}", av_err_str(ret));
                exit_code = 1;
                goto cleanup;
            }

            // После send — снова выкачать кадры
            while ((ret = avcodec_receive_frame(c, frame)) == 0) {
                if (process_frame(outfilename, frame, sw_frame, &frame_count) < 0) {
                    exit_code = 1;
                    goto cleanup;
                }
            }
        }
        av_packet_unref(pkt);
    }

    // ------------------------------------------------------------------
    // 5. Flush декодера
    // ------------------------------------------------------------------
    ret = avcodec_send_packet(c, NULL);
    if (ret < 0) {
        spdlog::error("flush send_packet failed: {}", av_err_str(ret));
        exit_code = 1;
    }
    while (true) {
        ret = avcodec_receive_frame(c, frame);
        if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
            break;
        if (ret < 0) {
            spdlog::error("flush receive_frame failed: {}", av_err_str(ret));
            exit_code = 1;
            break;
        }
        if (process_frame(outfilename, frame, sw_frame, &frame_count) < 0) {
            exit_code = 1;
            break;
        }
    }

cleanup:
    spdlog::info("Decoded {} frames", frame_count);
    av_frame_free(&frame);
    av_frame_free(&sw_frame);
    av_packet_free(&pkt);
    avcodec_free_context(&c);
    av_buffer_unref(&hw_device_ctx);
    avformat_close_input(&fmt_ctx);
    return exit_code;
}
