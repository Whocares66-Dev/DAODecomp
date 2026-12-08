// Game project precompiled header (compiled once per (flags, bucket) via src/Game/GamePCH.cpp and
// tools/pch_build.py). Keep this set tight and macro-clean (no <windows.h>, no <xmmintrin.h>, no <math.h>,
// no SmartData/Attribute.h, no Gff4/BlockRef.h, no LocString.h, no InputModes.h).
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
#include "Messages/ClassInfo.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "CRules.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "CClientOptions.h"
#include "NoWinClassMacros.h"
#ifdef CreateFile
#undef CreateFile
#endif
#ifdef CreateMetaFile
#undef CreateMetaFile
#endif
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
