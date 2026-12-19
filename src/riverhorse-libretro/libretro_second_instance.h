// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "libretro.h"

namespace LibretroSecondInstance {

/// Returns the environment callback this copy of the core has to use.
retro_environment_t SelectEnvironment(retro_environment_t frontend_environment);

/// True if the frontend loaded this library from a copy of the core, to run ahead of the first instance.
bool IsActive();

} // namespace LibretroSecondInstance
