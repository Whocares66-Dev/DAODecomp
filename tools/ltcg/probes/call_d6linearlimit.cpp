// LTCG probe caller (aligned root).
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
double volatile g_ltcgD;
GraphicsStructures::PHYToBlueprintBuilder* volatile g_ltcgB;
float* volatile g_ltcgDesc;
extern "C" void __cdecl ltcg_entry(void)
{
    volatile double keep = g_ltcgD;
    // the builder calls its setters one after another on the same object, `this` kept in ecx
    GraphicsStructures::PHYToBlueprintBuilder* b = g_ltcgB;
    b->GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(g_ltcgDesc);
    b->GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearLimit(g_ltcgDesc);
    g_ltcgD = keep;
}
// In the exe CopyJointLimitSoftDesc keeps its __stdcall convention: its address escapes here.
namespace Physics { void __stdcall CopyJointLimitSoftDesc(float* dest, float* src); }
typedef void (__stdcall *CopyFn)(float*, float*);
CopyFn volatile g_ltcgEscapeCopy = &Physics::CopyJointLimitSoftDesc;
