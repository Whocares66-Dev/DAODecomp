#pragma once
#include "LocString.h"
#include "Map.h"

// InputWord uses the four key text maps. The other copies have the same
// constructor (0x00411280) and destructor (0x00411340).
typedef Map<int, LocString> MapWithDescriptor;
