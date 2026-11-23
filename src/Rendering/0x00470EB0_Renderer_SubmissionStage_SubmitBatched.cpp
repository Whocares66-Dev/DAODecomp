extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include "Graphics/MaterialTechnique.h"
#include <xmmintrin.h>

// These two verified headers provide their own declarations of shared dependencies.
#include "Graphics/MaterialSemantic.h"

template<class T> struct SubmissionPassArray {
 int alval; T* first; T* last; T* end;
 __forceinline unsigned size() const {
     if (!first)
         return 0;
     return static_cast<unsigned>(last - first);
 }
 __forceinline T* data() {
     T* p = first;
     if (!p || static_cast<unsigned>(last - p) <= 0)
         return 0;
     if (p > last)
         _invalid_parameter_noinfo();
     if (p >= last)
         _invalid_parameter_noinfo();
     return p;
 }
};
namespace Graphics {
class MaterialObjectInstance {
public:
    char pad0[0xc];
    MaterialSemantic* semantic;
    char pad10[0x2c];
    MaterialSemantic* semantic3c;
    int unk40;
    MaterialObjectInstance* instance;

    void* ResolveShader();

    __forceinline MaterialTechnique* GetTechnique() {
        if (instance)
            return static_cast<MaterialTechnique*>(instance->ResolveShader());
        if (semantic3c)
            return reinterpret_cast<MaterialTechnique*>(semantic3c->GetTechnique());
        return reinterpret_cast<MaterialTechnique*>(semantic->GetTechnique());
    }
};
}

class RenderItem;

struct Matrix4x4 {
    __m128 r0, r1, r2, r3;
};

struct RenderContext {
    char pad0[0x40];
    Matrix4x4 mat40, mat80;
    char padC0[0x28];
    RenderItem* unkE8;
};

class RenderItem {
public:
    virtual void vf00();
    virtual void vf04(void*);
    virtual const Matrix4x4& vf08();
    virtual const Matrix4x4& vf0C();
    virtual void vf10();
    virtual void vf14(RenderContext*);
    virtual Graphics::MaterialObjectInstance* vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44(RenderContext*, Graphics::MaterialPass*, unsigned);
};

class AffinityDirective {
public:
    virtual void vf00();
    virtual void vf04(SubmissionPassArray<RenderItem*>*);
};

namespace Renderer {
class SubmissionStage {
public:
    int pad0[4];
    SubmissionPassArray<RenderItem*> items10;
    SubmissionPassArray<AffinityDirective*> items20;
    SubmissionPassArray<AffinityDirective*> items30;
    void SubmitBatched(RenderContext*);
};
}

__forceinline void GetPassesData(SubmissionPassArray<Graphics::MaterialPass*>* passes,
                                 Graphics::MaterialPass**& data) {
    data = passes->data();
}

// FUNCTION: 0x00470EB0
void Renderer::SubmissionStage::SubmitBatched(RenderContext* ctx) {
    using Graphics::MaterialObjectInstance;
    using Graphics::MaterialPass;
    using Graphics::MaterialTechnique;

    unsigned nodeCount = items10.size();
    if (!nodeCount)
        return;

    unsigned preDirectiveCount = items20.size();
    __declspec(align(8)) SubmissionPassArray<RenderItem*>* list = &items10;
    AffinityDirective** preDirectives = items20.data();
    AffinityDirective** postDirectives = items30.data();
    RenderItem** nodes = list->data();
    unsigned nodeIndex;
    for (nodeIndex = 0; nodeIndex < preDirectiveCount; ++nodeIndex)
        preDirectives[nodeIndex]->vf04(list);

    nodeIndex = 0;
    unsigned batchStart = 0;
    RenderItem* node = nodes[0];
    MaterialObjectInstance* material = node->vf18();
    MaterialTechnique* technique = material->GetTechnique();
    unsigned char canBatch = technique->unk22;
    SubmissionPassArray<MaterialPass*>* passes = reinterpret_cast<SubmissionPassArray<MaterialPass*>*>(technique->vf0C());
    MaterialPass** passData;
    GetPassesData(passes, passData);
    unsigned passCount = passes->size();
    unsigned passIndex = 0;
    MaterialPass* pass = *passData;

    if (nodeIndex < nodeCount) {
        do {
            if (!passIndex)
                node->vf40();
            ctx->unkE8 = node;
            const Matrix4x4& firstMatrix = node->vf0C();
            ctx->mat40.r0 = firstMatrix.r0;
            ctx->mat40.r1 = firstMatrix.r1;
            ctx->mat40.r2 = firstMatrix.r2;
            ctx->mat40.r3 = firstMatrix.r3;
            const Matrix4x4& secondMatrix = node->vf08();
            ctx->mat80.r0 = secondMatrix.r0;
            ctx->mat80.r1 = secondMatrix.r1;
            ctx->mat80.r2 = secondMatrix.r2;
            ctx->mat80.r3 = secondMatrix.r3;
            node->vf44(ctx, pass, passIndex);

            unsigned nextIndex = nodeIndex + 1;
            bool lastNode = nextIndex == nodeCount;
            MaterialTechnique* nextTechnique;
            if (!lastNode) {
                unsigned index = static_cast<const volatile unsigned&>(nodeIndex);
                node = nodes[index + 1];
                material = node->vf18();
                if (material->instance) {
                    nextTechnique = static_cast<MaterialTechnique*>(material->instance->ResolveShader());
                    goto checkBatch;
                }
            }
            if (lastNode) {
                node = 0;
                nextTechnique = 0;
checkBatch:
                if (canBatch && nextTechnique == technique) {
                    nodeIndex = nextIndex;
                    continue;
                }
            } else {
                if (material->semantic3c) {
                    nextTechnique = reinterpret_cast<MaterialTechnique*>(material->semantic3c->GetTechnique());
                    _ReadWriteBarrier();
                } else {
                    nextTechnique = reinterpret_cast<MaterialTechnique*>(material->semantic->GetTechnique());
                }
                if (canBatch && nextTechnique == technique) {
                    nodeIndex = nextIndex;
                    continue;
                }
            }
            ++passIndex;
            if (passIndex < passCount) {
                pass = passData[passIndex];
                node = nodes[batchStart];
                nodeIndex = batchStart;
            } else {
                if (lastNode)
                    break;
                technique = nextTechnique;
                canBatch = technique->unk22;
                batchStart = nextIndex;
                nodeIndex = nextIndex;
                passes = reinterpret_cast<SubmissionPassArray<MaterialPass*>*>(technique->vf0C());
                GetPassesData(passes, passData);
                passCount = passes->size();
                pass = *passData;
                passIndex = 0;
            }
        } while (static_cast<const volatile unsigned&>(nodeIndex) < nodeCount);
    }

    unsigned postDirectiveCount = items30.size();
    for (nodeIndex = 0; nodeIndex < postDirectiveCount; ++nodeIndex)
        postDirectives[nodeIndex]->vf04(list);
}
