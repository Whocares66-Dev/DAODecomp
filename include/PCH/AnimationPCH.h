// Animation project precompiled header (compiled once per (flags, bucket) via src/Animation/AnimationPCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no <xmmintrin.h>, no <math.h>,
// no Math/Vector4f.h, no Quaternion.h, no GraphicsStructures/Object.h, no OC3Ent/Face/*.h).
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
#include <hash_map>

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Map.h"
#include "StringMap.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"
#include "Graphics/IBaseObject.h"
#include "CRules.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
