// Candidate for 0x00597000 GraphicsStructures::ParseEmitterAttachmentType.
#include "ECBase/ECString.h"



namespace GraphicsStructures {
class GraphicsStructures {
public:
    static int __stdcall ParseEmitterAttachmentType(void* name);
};
}

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString* name, const ECBase::ECString& other)
{
    return name->EqualsNoCase((ECBase::ECString*)&other);
}

// FUNCTION: 0x00597000
int __stdcall GraphicsStructures::GraphicsStructures::ParseEmitterAttachmentType(void* name)
{
    bool bVar1;
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "AllShapes");
    if (bVar1) {
        return 1;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "Node");
    if (bVar1) {
        return 2;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "Shape");
    if (bVar1) {
        return 3;
    }
    bVar1 = EqualsNoCase((ECBase::ECString*)name, "ParentCrust");
    return bVar1 ? 4 : 1;
}
