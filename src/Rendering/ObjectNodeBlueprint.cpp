#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Math/Matrix4x4f.h" // verified class header (tools/adopt.py)
#include "Quaternion.h"

namespace GraphicsStructures {

class DrawBatchStandIn {
public:
    virtual ~DrawBatchStandIn();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void* collector);
};



}

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Rendering/0x005B0590_GraphicsStructures_ObjectNodeUsePointBlueprint_GetMemoryFootprint.cpp

// FUNCTION: 0x005B0590
void GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x130;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From src/Rendering/0x005B0AA0_GraphicsStructures_ObjectNodeEmitterTargetBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B0AA0
void GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From src/Rendering/0x005715F0_GraphicsStructures_ObjectNodeBlueprint_GetFilteredTreeSize.cpp
// FUNCTION: 0x005715F0
int GraphicsStructures::ObjectNodeBlueprint::GetFilteredTreeSize()
{
    int size = 0;
    if (!vf34())
        size = GetNodeSize();
    for (unsigned int i = 0; i < children.size(); ++i)
        size += (*children.GetOrDefault(i))->GetFilteredTreeSize();
    return size;
}

// From src/Rendering/0x00571670_GraphicsStructures_ObjectNodeBlueprint_UpdateNodeTree.cpp
// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(
    ObjectNode* node, char** a, Object* b, ObjectBlueprint* c, int* d)
{
    bool result = *GetAddress_0xC0() == *node->blueprint->GetAddress_0xC0();
    unsigned ni = 0;
    unsigned bi = 0;
    unsigned nodeCount = node->children.size();
    ObjectNodeBlueprint** first = children.RawFirst();
    unsigned bpCount;
    if (!first)
        bpCount = 0;
    else {
        ObjectNodeBlueprint** last = children.RawLast();
        __assume(first <= last);
        bpCount = unsigned(last - first);
    }
    if (physicsDescription)
        node->blueprint = this;
    while (bi < bpCount) {
        if (ni >= nodeCount)
            break;
        if (!children[bi]->vf34()) {
            ++bi;
            continue;
        }
        {
            if (node->children[ni]->blueprint->vf34()) {
                result &= children[bi]->UpdateNodeTree(node->children[ni], a, b, c, d);
                ++bi;
            }
            ++ni;
        }
    }
    for (unsigned i = 0; i < bpCount; ++i) {
        if (!children[i]->vf34()) {
            int count = 0;
            node->AddChild(children[i]->Instantiate(a, &count, b, 0, c, d));
        }
    }
    return result;
}

// From src/Rendering/0x005718A0_GraphicsStructures_ObjectNodeBlueprint_ComputeBindMatrices.cpp
// FUNCTION: 0x005718A0
void GraphicsStructures::ObjectNodeBlueprint::ComputeBindMatrices(
    const float* parentRotation4, const float* parentPosition4)
{
    Quaternion local_80;
    Quaternion::Multiply(&local_80, *(const Quaternion*)parentRotation4, *(const Quaternion*)localRot);
    Math::Vector4f local_70;
    Math::Vector4f local_60;

    Vector3* pfVar4 = Quaternion::RotateVector(
        (Vector3*)&local_60, (const Quaternion*)parentRotation4, (const Vector3*)&translation);
    __m128 rot = *(__m128*)pfVar4;
    __m128 pos = *(__m128*)parentPosition4;
    *(__m128*)&local_70 = _mm_add_ps(pos, rot);
    Math::Matrix4x4f::FromQuaternionTranslation(bindMatrix, (float*)&local_80, (float*)&local_70);
    struct {
        Math::Vector4f row0, row1, row2, row3;
    } local_50;
    float* inv = ((Math::Matrix4x4f*)bindMatrix)->InverseRigid((float*)&local_50);

    *(__m128*)&bindInverseMatrix[0] = *(__m128*)&inv[0];
    *(__m128*)&bindInverseMatrix[4] = *(__m128*)&inv[4];
    *(__m128*)&bindInverseMatrix[8] = *(__m128*)&inv[8];
    *(__m128*)&bindInverseMatrix[12] = *(__m128*)&inv[12];

    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        (*(ObjectNodeBlueprint**)children.GetOrDefault(i))
            ->ComputeBindMatrices((const float*)&local_80, (const float*)&local_70);
    }
}

// From src/Rendering/0x00571520_GraphicsStructures_ObjectNodeBlueprint_CollectResourceFootprint.cpp
// FUNCTION: 0x00571520
void GraphicsStructures::ObjectNodeBlueprint::CollectResourceFootprint(void* collector)
{
    if (drawBatch) {
        ((DrawBatchStandIn*)drawBatch)->vf38(collector);
    }
}
