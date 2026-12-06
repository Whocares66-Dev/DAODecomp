// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Object.h"
extern const float DAT_00AFA650 = 1e-12f;
extern const float DAT_00AFDD34 = 1e-06f;
const float GraphicsStructures::Object::s_triggerSegmentTolerance = 0.5f;
extern const int DAT_00AF7EA0 = 5;
