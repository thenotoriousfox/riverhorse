// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "media_capture.h"

#include <memory>

class Error;

#define MEDIA_CAPTURE_FFMPEG_MAJORS(X) X(63) X(62) X(61) X(60)

#define MEDIA_CAPTURE_DECLARE_FFMPEG_BACKEND(major)                                                                    \
  namespace MediaCaptureFFmpeg##major {                                                                                \
  bool Load(Error* error);                                                                                             \
  std::unique_ptr<MediaCapture> Create(Error* error);                                                                  \
  MediaCapture::ContainerList GetContainerList();                                                                      \
  MediaCapture::CodecList GetVideoCodecList(const char* container);                                                    \
  MediaCapture::CodecList GetAudioCodecList(const char* container);                                                    \
  }
MEDIA_CAPTURE_FFMPEG_MAJORS(MEDIA_CAPTURE_DECLARE_FFMPEG_BACKEND)
#undef MEDIA_CAPTURE_DECLARE_FFMPEG_BACKEND
