#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxLinkFn.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxObjectClass;

FxClass *g_fxFaceGraphNodeLinkClass;

// FUNCTION: 0x00A12EB0
void FxFaceGraphNodeLink::SetNode(FxFaceGraphNode *target)
{
    if (target)
    {
        node = target;
        nameA = target->name;
    }
    else
    {
        nameA = FxName::NullName;
    }
}

// FUNCTION: 0x00A12EE0
template <> FxArray<float> *FxArray<float>::InitializeCopy(const FxArray &other)
{
    unsigned int length = other.count;
    data = AllocateArrayStorage<float>(length);
    capacity = length;
    count = 0;
    while (count < other.count)
        AppendWord(other.data[count]);
    return this;
}

// FUNCTION: 0x00A13100
FxFaceGraphNodeLink::FxFaceGraphNodeLink()
    : nameA(FxName::NullName), node(0), nameB(FxName::NullName), linkFnType(-1), list(0u)
{
}

// FUNCTION: 0x00A13190 OC3Ent::Face::FxFaceGraphNodeLink::`scalar deleting destructor'

// Placed here so the only TU emitting FxObject::vftable and FxObject's scalar deleting
// destructor COMDAT (0x00A12AF0) sees inline FxObject::~FxObject().
// FUNCTION: 0x00A12F50
FxFaceGraphNodeLink::FxFaceGraphNodeLink(const FxFaceGraphNodeLink &other)
    : FxObject(other), FxDataContainer(other), nameA(other.nameA), node(other.node), nameB(other.nameB),
      linkFnType(other.linkFnType), list(other.list)
{
}

// FUNCTION: 0x00A12FF0
FxFaceGraphNodeLink::~FxFaceGraphNodeLink()
{
}

// FUNCTION: 0x00A13080
void FxFaceGraphNodeLink::Serialize(FxArchive &arc)
{
    FxObject::Serialize(arc);
    arc.SerializeClassVersion("FxFaceGraphNodeLink", 0, 0);
    FxLinkFnParameters::Serialize(arc << nameA << nameB, list);
    linkFnType = GetLinkFunctionType(nameB);
    if (!linkFnType)
    {
        FxArray<float> empty;
        list.Swap(empty);
    }
}

// FUNCTION: 0x00A131B0
FxObject *FxFaceGraphNodeLink::CreateObject()
{
    return new FxFaceGraphNodeLink;
}

// FUNCTION: 0x00A13220
FxClass *FxFaceGraphNodeLink::ConstructClassDesc()
{
    return new FxClass("FxFaceGraphNodeLink", 0,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxFaceGraphNodeLink), FxFaceGraphNodeLink::CreateObject);
}

// FUNCTION: 0x00A132B0
FxClass *FxFaceGraphNodeLink::vf00()
{
    FxClass *type = g_fxFaceGraphNodeLinkClass;
    if (!type)
        g_fxFaceGraphNodeLinkClass = type = FxFaceGraphNodeLink::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A132D0
void FxFaceGraphNodeLink::vf04()
{
    FxClass *type = g_fxFaceGraphNodeLinkClass;
    if (!type)
        g_fxFaceGraphNodeLinkClass = type = FxFaceGraphNodeLink::ConstructClassDesc();
    type->GetCurrentVersion();
}

} // namespace Face
} // namespace OC3Ent
