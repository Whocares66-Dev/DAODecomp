#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include <intrin.h>

namespace OC3Ent {
namespace Face {

FxArchive& SerializeLinkParameters(FxArchive& arc, FxArray<float>& values);
int GetLinkFunctionType(const FxName& name);

template<>
__forceinline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(float));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass* DAT_00C4BDA0;
FxClass* CreateFxObjectClass();
FxObject* FUN_00A131B0();

extern FxClass* DAT_00C4BDA8;
FxClass* CreateFxFaceGraphNodeLinkClass();

// FUNCTION: 0x00A12EB0
void FxFaceGraphNodeLink::FUN_00A12EB0(FxFaceGraphNode* node)
{
    if (node) {
        unkC = node;
        nameA = node->name;
    } else {
        nameA = FxName::NullName;
    }
}

// FUNCTION: 0x00A12F50
FxFaceGraphNodeLink::FxFaceGraphNodeLink(const FxFaceGraphNodeLink& other)
    : FxDataContainer(other), nameA(other.nameA), unkC(other.unkC), nameB(other.nameB),
      unk14(other.unk14), list(other.list)
{
}

// FUNCTION: 0x00A12FF0
FxFaceGraphNodeLink::~FxFaceGraphNodeLink()
{
}

// FUNCTION: 0x00A13190 OC3Ent::Face::FxFaceGraphNodeLink::`scalar deleting destructor'

// FUNCTION: 0x00A131B0
FxObject* FUN_00A131B0()
{
    return new FxFaceGraphNodeLink;
}

// FUNCTION: 0x00A13220
FxClass* CreateFxFaceGraphNodeLinkClass()
{
    return new FxClass("FxFaceGraphNodeLink", 0,
        DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
        sizeof(FxFaceGraphNodeLink), FUN_00A131B0);
}

}
}
