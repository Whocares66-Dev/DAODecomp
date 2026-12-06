// Online project precompiled header (compiled once per (flags, bucket) via src/Online/OnlinePCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no OnlineFeatures.h,
// no MemberFunctionMessageHandler.h).
#pragma once

#include <new>
#include <cstddef>
#include <cstring>
#include <limits>
#include <algorithm>
#include <functional>
#include <utility>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <hash_map>

#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Core/ListQueue.h"
#include "Messages/ClassInfo.h"
#include "Messages/MessageReceiver.h"
#include "SmartData/IAttribute.h"
#include "Online/HttpRequest.h"
