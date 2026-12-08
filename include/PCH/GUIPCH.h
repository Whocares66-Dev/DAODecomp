// GUI & Messaging project precompiled header (compiled once per (flags, bucket) via
// src/GUI/GUIPCH.cpp and tools/pch_build.py). Keep this set tight and macro-clean
// (no <windows.h>, no <xmmintrin.h>, no gfx/*.h, no MemberFunctionMessageHandler.h)
// so GUI and Messaging translation units can include "PCH/GUIPCH.h" first without
// macro, GEXPORT, or codegen pollution.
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

#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Messages/ClassInfo.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/DataStream.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
