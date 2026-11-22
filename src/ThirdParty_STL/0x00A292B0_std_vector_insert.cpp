#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// ModelPlacement.h supplies its own minimal STL declarations.
#define std ModelPlacementSTL
#include "EC/ModelPlacement.h"
#undef std

typedef std::vector<EC::ModelPlacement::LightmapAtlas> AtlasVector;

// FUNCTION: 0x00A292B0 std::vector<EC::ModelPlacement::LightmapAtlas>::insert
template AtlasVector::iterator AtlasVector::insert(iterator, const value_type&);
