#include "Renderer/SubmissionStage.h"
#include "Renderer/SubmissionClass.h"
#include "Renderer/RenderContext.h"
#include "Renderer/ISubmissionOperation.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

bool Renderer::SubmissionClass::GetFirstObjectMaterial(void** out)
{
    ECBase::ECDynArray<void*>* v = reinterpret_cast<ECBase::ECDynArray<void*>*>(&objects);
    if (!v->empty()) {
        Graphics::IRenderableNode* o = static_cast<Graphics::IRenderableNode*>((*v)[0]);
        void* m = o->GetMaterialInstance();
        if (m != 0) {
            void* r = static_cast<SmartData::Attribute<void*>*>(m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}

template<class T>
static __forceinline T* VecBegin(std::vector<T>& v)
{
    if (!v.empty())
        return &v.front();
    return 0;
}

class Core {
public:
    void VectorClear(char flag);
};

// FUNCTION: 0x00470C00
void Renderer::SubmissionStage::SubmitMultipass(RenderContext* ctx)
{
    unsigned int preCount = items20.size();
    std::vector<RenderItem*>* list = &items10;
    unsigned int objCount = list->size();
    ISubmissionOperation** preOps = reinterpret_cast<ISubmissionOperation**>(VecBegin(items20));
    ISubmissionOperation** postOps = reinterpret_cast<ISubmissionOperation**>(VecBegin(items30));
    Graphics::IRenderableNode** objects = reinterpret_cast<Graphics::IRenderableNode**>(VecBegin(*list));

    for (unsigned int i = 0; i < preCount; ++i)
        preOps[i]->Execute(list);

    {
        void* material;
        if (reinterpret_cast<SubmissionClass*>(this)->GetFirstObjectMaterial(&material)) {
            for (unsigned int i = 0; i < objCount; ++i)
                objects[i]->UpdateBonePalette();

            unsigned int passCount = 0;
            Graphics::MaterialPass** passes = 0;
            if (material != 0) {
                Graphics::MaterialTechnique* tech = reinterpret_cast<Graphics::MaterialTechnique*>(
                    reinterpret_cast<Graphics::MaterialSemantic*>(material)->GetTechnique());
                ECBase::ECDynArray<Graphics::MaterialPass*>* passList = tech->vf0C();
                Graphics::MaterialPass** p = passList->Begin();
                passes = p;
                passCount = passList->size();
            }

            for (unsigned int passIdx = 0; passIdx < passCount; ++passIdx) {
                Graphics::MaterialPass* pass = passes[passIdx];
                for (unsigned int i = 0; i < objCount; ++i) {
                    ctx->probe = reinterpret_cast<ProbeSource*>(objects[i]);
                    __m128* m1 = reinterpret_cast<__m128*>(objects[i]->GetModelWorldMatrix());
                    ctx->objectMatrix[0] = m1[0];
                    ctx->objectMatrix[1] = m1[1];
                    ctx->objectMatrix[2] = m1[2];
                    ctx->objectMatrix[3] = m1[3];
                    __m128* m2 = reinterpret_cast<__m128*>(objects[i]->GetWorldMatrix());
                    ctx->partMatrix[0] = m2[0];
                    ctx->partMatrix[1] = m2[1];
                    ctx->partMatrix[2] = m2[2];
                    ctx->partMatrix[3] = m2[3];
                    objects[i]->RenderPasses(ctx, pass, reinterpret_cast<void*>(passIdx));
                }
            }
        }
    }

    unsigned int postCount = items30.size();
    for (unsigned int i = 0; i < postCount; ++i)
        postOps[i]->Execute(list);
}

// FUNCTION: 0x004720B0
void Renderer::SubmissionStage::ClearQueue()
{
    ((Core*)((char*)this + 0x10))->VectorClear(0);
}
