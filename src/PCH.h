// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs (original project material only)
// TMS project material. GPLv3 Section 7 terms: see ADDITIONAL_TERMS.md.
// Third-party material retains its own terms; see THIRD_PARTY_NOTICES.md.

#pragma once

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <Windows.h>
#include <spdlog/spdlog.h>

#if defined(_DEBUG) || !defined(_DLL) || _ITERATOR_DEBUG_LEVEL != 0
#error "The shared NG archive requires Release CRT and STL ABI (/MD, iterator level 0)."
#endif
