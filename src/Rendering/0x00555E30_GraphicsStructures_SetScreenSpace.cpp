#include "ECBase/ECString.h"

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeFloatParameter(void* node, void* name, float value);
    static void __cdecl SetScreenSpace(void* object8, bool screenSpace);
};

static __forceinline void SetNamedFloat(const ECBase::ECString& name, void* object8, float value)
{
    char* base = object8 ? (char*)object8 - 8 : 0;
    void* node = *(void**)(base + 0x58);
    GraphicsStructures::SetNodeTreeFloatParameter(node, (void*)&name, value);
}

// FUNCTION: 0x00555E30
void __cdecl GraphicsStructures::SetScreenSpace(void* object8, bool screenSpace)
{
    float value = screenSpace ? 1.0f : 0.0f;
    SetNamedFloat("screenspace", object8, value);
}
