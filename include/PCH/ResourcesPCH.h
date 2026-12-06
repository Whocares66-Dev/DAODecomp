// Resources project precompiled header (compiled once per (flags, bucket) via
// src/Resources/ResourcesPCH.cpp and tools/pch_build.py). Keep this set tight and macro-clean
// (no <windows.h>, no <xmmintrin.h>, no ECResMan/ResMan.h) so Resources translation units can
// include "PCH/ResourcesPCH.h" first without macro or codegen pollution.
#pragma once

#include <new>
#include <cstddef>
#include <cstring>
#include <cwchar>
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
#include "ECBase/ECList.h"
#include "Map.h"
#include "StringMap.h"
#include "ECFileAccess/Aliases.h"
#include "Resource.h"
#include "ResourceHandle.h"
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatFile.h"
