#include "ECBase/ECString.h"

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeParameter(void* node, void* name, void* value);
    static void __cdecl SetColor(void* object8, void* color);
};

// The object reaches its node tree after the name is built: the name is the first argument.
static __forceinline void SetNamedParameter(const ECBase::ECString& name, void* object8, void* value)
{
    int iVar2 = (object8 != 0) ? (int)object8 + -8 : 0;
    GraphicsStructures::SetNodeTreeParameter(*(void**)(iVar2 + 0x58), (void*)&name, value);
}

// FUNCTION: 0x00556170
void __cdecl GraphicsStructures::SetColor(void* object8, void* color)
{
    SetNamedParameter("color", object8, color);
}
