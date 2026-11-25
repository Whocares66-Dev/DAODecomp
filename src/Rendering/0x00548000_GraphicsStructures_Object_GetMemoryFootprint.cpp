#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "GraphicsStructures/ExportValue.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Animation/ModelAnimationTree.h"
#include "Physics/PhysicsObject.h"
extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

namespace GraphicsStructures {
__forceinline void GetExportFootprint(ExportValue& value, unsigned* system, unsigned* other)
{
    Graphics::MaterialArtVector4f* material =
        reinterpret_cast<Graphics::MaterialArtVector4f*>(&value);
    switch (value.valueType) {
    case 0:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int*)system, (int*)other);
        _ReadBarrier();
        break;
    case 1:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int*)system, (int*)other);
        _WriteBarrier();
        break;
    case 2:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int*)system, (int*)other);
        _ReadWriteBarrier();
        break;
    case 3:
        material->Graphics::MaterialArtVector4f::GetMemoryFootprint((int*)system, (int*)other);
        break;
    }
}
}
// FUNCTION: 0x00548000
void GraphicsStructures::Object::GetMemoryFootprint(int* system, int* other)
{
    unsigned i;
    unsigned int* po = (unsigned*)other;
    unsigned int* ps = (unsigned*)system;
    unsigned count;
    unsigned sys, oth;
    *ps = 0;
    *po = 0;
    *ps += 0x310;
    *ps += modelName.size() * 2;
    *ps += textureVariant.size() * 2;
    if (rootNode != 0) {
        rootNode->GetMemoryFootprint((int*)&sys, (int*)&oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = animationTrees.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            animationTrees[i]->GetMemoryFootprint((int*)&sys, (int*)&oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (physicsObject != 0) {
        physicsObject->GetMemoryFootprint((int*)&sys, (int*)&oth);
        *ps += sys;
        *po += oth;
    }
    {
        count = exportValues.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            ExportValue* e;
            if (i < exportValues.InlineSize()) {
                e = exportValues.RawFirst() + i;
            } else {
                e = &s_nullExportValue;
            }
            GetExportFootprint(*e, &sys, &oth);
            *ps += sys;
            *po += oth;
        }
    }
    {
        count = dependencies.InlineSize();
        _ReadWriteBarrier();
        for (i = 0; i < count; ++i) {
            dependencies[i]->GetMemoryFootprint((int*)&sys, (int*)&oth);
            *ps += sys;
            *po += oth;
        }
    }
    if (triggerSubObject != 0) {
        triggerSubObject->GetMemoryFootprint((int*)&sys, (int*)&oth);
        *ps += sys;
        *po += oth;
    }
    if (remoteMaterial != 0) {
        *ps += 0x40;
    }
}

