// AI project precompiled header (compiled once per (flags, bucket) via src/AI/AIPCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no <xmmintrin.h>,
// no <math.h>, no MemberFunctionMessageHandler.h, no Pathfinding/Grid.h).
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
#include "Math/Vector3.h"
#include "Math/Float4.h"
