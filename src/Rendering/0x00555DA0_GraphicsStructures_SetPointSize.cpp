#include "ECBase/ECString.h"

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeFloatParameter(void* node, void* name, float value);
    static void __cdecl SetPointSize(void* object8, float size);
};

static __forceinline void SetNamedFloat(const ECBase::ECString& name, void* object8, float value)
{
    int iVar2;
    if (object8 != 0) {
        iVar2 = (int)object8 - 8;
    } else {
        iVar2 = 0;
    }
    void* node = *(void**)(iVar2 + 0x58);
    GraphicsStructures::SetNodeTreeFloatParameter(node, (void*)&name, value);
}

// FUNCTION: 0x00555DA0
void __cdecl GraphicsStructures::SetPointSize(void* object8, float size)
{
    SetNamedFloat("pointsize", object8, size);
}
