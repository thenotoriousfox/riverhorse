// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#include "libretro_second_instance.h"

#include "common/file_system.h"

#include <filesystem>
#include <system_error>

#ifdef _WIN32
#include "common/windows_headers.h"
#else
#include <dlfcn.h>
#endif

namespace LibretroSecondInstance {

static retro_environment_t s_frontend_environment;
static bool s_active = false;

static std::filesystem::path GetLoadedLibraryPath()
{
#ifdef _WIN32
  HMODULE module = nullptr;
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(&GetLoadedLibraryPath), &module))
  {
    return {};
  }

  std::wstring path(UNICODE_STRING_MAX_CHARS, L'\0');
  path.resize(GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size())));
  return path;
#else
  Dl_info info;
  if (!dladdr(reinterpret_cast<const void*>(&GetLoadedLibraryPath), &info) || !info.dli_fname)
    return {};

  return info.dli_fname;
#endif
}

static bool IsLoadedFromCopy(retro_environment_t environment)
{
  const char* core_path = nullptr;
  if (!environment(RETRO_ENVIRONMENT_GET_LIBRETRO_PATH, &core_path) || !core_path)
    return false;

#ifdef _WIN32
  const std::filesystem::path frontend_path(FileSystem::GetWin32Path(core_path));
#else
  const std::filesystem::path frontend_path(core_path);
#endif

  std::error_code error;
  if (!std::filesystem::is_regular_file(frontend_path, error))
    return false;

  const bool same_file = std::filesystem::equivalent(frontend_path, GetLoadedLibraryPath(), error);
  return !error && !same_file;
}

static bool RETRO_CALLCONV FilteredEnvironment(unsigned command, void* data)
{
  switch (command)
  {
    case RETRO_ENVIRONMENT_SET_AUDIO_BUFFER_STATUS_CALLBACK:
    case RETRO_ENVIRONMENT_SET_CONTROLLER_INFO:
    case RETRO_ENVIRONMENT_SET_CORE_OPTIONS:
    case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2:
    case RETRO_ENVIRONMENT_SET_DISK_CONTROL_EXT_INTERFACE:
    case RETRO_ENVIRONMENT_SET_HW_RENDER:
    case RETRO_ENVIRONMENT_SET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE:
    case RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS:
    case RETRO_ENVIRONMENT_SET_MEMORY_MAPS:
    case RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO:
      return false;

    default:
      return s_frontend_environment(command, data);
  }
}

retro_environment_t SelectEnvironment(retro_environment_t frontend_environment)
{
  s_frontend_environment = frontend_environment;
  s_active = IsLoadedFromCopy(frontend_environment);
  return s_active ? &FilteredEnvironment : frontend_environment;
}

bool IsActive()
{
  return s_active;
}

} // namespace LibretroSecondInstance
