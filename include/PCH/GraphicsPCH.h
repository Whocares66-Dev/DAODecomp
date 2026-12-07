// Graphics project precompiled header (compiled once per (flags, bucket) via
// src/Rendering/GraphicsPCH.cpp and tools/pch_build.py). Keep this set tight
// and macro-clean (no <windows.h>, no <d3d9.h>, no gfx/*.h, no Math/Plane.h).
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

#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
