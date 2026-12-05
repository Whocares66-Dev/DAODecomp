// Graphics project precompiled header (compiled once per (flags, bucket) via
// src/Rendering/GraphicsPCH.cpp and tools/pch_build.py). Keep this set tight
// and macro-clean (no <windows.h>, no <d3d9.h>, no <xmmintrin.h>, no <math.h>,
// no gfx/*.h).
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
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/Rect.h"
#include "Graphics/DisplaySettings.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/IBaseObject.h"
