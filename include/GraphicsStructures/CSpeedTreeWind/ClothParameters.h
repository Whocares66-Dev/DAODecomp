// C++ requires this nested class to be defined in CSpeedTreeWind's body.
// Direct inclusion first loads the containing class; its scoped include emits
// the definition below.
#ifndef DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
#include "GraphicsStructures/CSpeedTreeWind.h"
#else
class ClothParameters {
public:
    float values[10];
    char padB8[8];
    ClothDirection direction;
    ClothParameters();
};
#endif
