#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxPhonemeMap.h"
namespace OC3Ent { namespace Face {
void cleanup(); struct Cleanup { int x; Cleanup() : x(0) {} ~Cleanup() { if (x) cleanup(); } };
// Initializes the phoneme map's two empty arrays.
// FUNCTION: 0x00A177A0
FxPhonemeMap::FxPhonemeMap() { Cleanup cleanup; }
}}




