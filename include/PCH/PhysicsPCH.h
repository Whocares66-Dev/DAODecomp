// Physics project precompiled header (compiled once per (flags, bucket) via
// src/Physics/PhysicsPCH.cpp and tools/pch_build.py). Keep this set tight and macro-clean
// (no <NxPhysics.h>, no <windows.h>, no <xmmintrin.h>, no <math.h>) so Physics and
// ThirdParty_PhysX translation units can include "PCH/PhysicsPCH.h" first without macro or
// codegen pollution.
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
#include "WStringMap.h"
#include "Math/Vector3.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/Contact.h"
