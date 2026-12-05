// Core project precompiled header (compiled once per (flags, bucket) via src/Core/CorePCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no <xmmintrin.h>)
// so every Core translation unit can include "PCH/CorePCH.h" first without macro or codegen pollution.
#pragma once

#include <new>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <string>
#include <vector>
#include <map>
#include <list>

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
