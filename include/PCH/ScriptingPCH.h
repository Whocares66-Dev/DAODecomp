// Scripting project precompiled header (compiled once per (flags, bucket) via
// src/Scripting/ScriptingPCH.cpp and tools/pch_build.py). Keep this set tight and macro-clean
// (no <windows.h>, no <xmmintrin.h>, no CVirtualMachine.h, no LocString.h).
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
#include "ECBase/ECList.h"
#include "Core/ListQueue.h"
#include "Map.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECFileAccess/Aliases.h"
#include "SmartData/IAttribute.h"
