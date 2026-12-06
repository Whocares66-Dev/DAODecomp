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
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "Math/VectorUA4f.h"
#include "Math/PointUA4f.h"
#include "Math/Float4.h"
#include "Math/Matrix4x4f.h"
#include "Math/AABB.h"
#include "Math/Sphere.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/Rect.h"
#include "Graphics/DisplaySettings.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/IBaseObject.h"
