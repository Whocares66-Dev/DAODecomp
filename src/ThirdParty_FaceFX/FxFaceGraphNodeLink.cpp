#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

FxArchive &FUN_00A11620(FxArchive &archive, FxFaceGraphNode *&node);

int GetLinkFunctionType(const FxName &name);

template <> __forceinline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(float));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass *g_fxObjectClass;
FxObject *FUN_00A131B0();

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
    float *storage;
    if (length == 0)
        storage = 0;
    else
        storage = static_cast<float *>(FxAlloc(length * sizeof(float)));
    data = storage;
    capacity = length;
    count = 0;
    while (count < other.count)
    {
        float *out = data + count;
        if (out)
            *out = other.data[count];
        ++count;
    }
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
        FxArray<float> *__restrict params = &list;
        float *data = static_cast<float *volatile &>(params->data);
        static_cast<float *volatile &>(params->data) = 0;
        unsigned capacity = static_cast<volatile unsigned &>(params->capacity);
        static_cast<volatile unsigned &>(params->capacity) = 0;
        static_cast<volatile unsigned &>(params->count) = 0;
        FxFree(data, capacity * sizeof(float));
    }
}

// FUNCTION: 0x00A131B0
FxObject *FUN_00A131B0()
{
    return new FxFaceGraphNodeLink;
}

// FUNCTION: 0x00A13220
FxClass *FxFaceGraphNodeLink::ConstructClassDesc()
{
    return new FxClass("FxFaceGraphNodeLink", 0,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxFaceGraphNodeLink), FUN_00A131B0);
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
