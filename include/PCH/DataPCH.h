// Data project precompiled header (compiled once per (flags, bucket) via src/Data/DataPCH.cpp
// and tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>,
// no SmartData/Attribute.h: it is explicitly specialized before inclusion in several Data TUs).
#pragma once

#include <new>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <list>
#include <hash_map>

#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
