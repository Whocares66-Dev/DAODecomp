// App project precompiled header (compiled once per (flags, bucket) via src/App/AppPCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no <xmmintrin.h>,
// no MemberFunctionMessageHandler.h).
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
#include "ECBase/ECList.h"
#include "Core/ListQueue.h"
#include "Math/VectorUA4f.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "ECFileAccess/Aliases.h"
