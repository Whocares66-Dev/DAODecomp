// Keep the headers' partial stage and group declarations separate.
#include "Renderer/ISubmissionOperation.h" // verified class header (tools/adopt.py)
#define SubmissionStage SubmissionGroupStage
#include "Renderer/SubmissionGroup.h"
#undef SubmissionStage
#define SubmissionStage QueueProgramStage
#define SubmissionGroup QueueProgramGroup
#include "Renderer/SubmissionQueueProgram.h"
#undef SubmissionGroup
#undef SubmissionStage

#include "Stub.h"

namespace GraphicsStructures
{
class ObjectNodeEmitterBlueprint
{
  public:
    void *GetMaterialName();
};

class VbaseObj
{
  public:
    virtual void Vf0();
    virtual void *Vf4();
};
} // namespace GraphicsStructures

namespace Renderer
{

class SubmissionStage
{
  public:
    void AddOperation(void *op);
    void AddAffinityDirective(void *directive);
};

void *CreateAffinityDirective(int a, void *b);
} // namespace Renderer

namespace GraphicsStructures
{
class MeshParticle
{
};

template <class T> class ObjectNodeEmitterMesh
{
  public:
    bool InitializeDrawBatch();

  private:
    char pad0[0x310];
    ObjectNodeEmitterBlueprint *blueprint;
    char pad1[0x50c - 0x314];
    Renderer::SubmissionQueueProgram queue;
    int unk564;
};
} // namespace GraphicsStructures

// FUNCTION: 0x00583420
template <> bool GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::InitializeDrawBatch()
{
    queue.Reset();
    void *s = reinterpret_cast<Stub *>(blueprint)->GetAddress_0x150();
    void *p2;
    if (*(unsigned int *)((char *)s + 0x18) >= 8)
        p2 = *(void **)((char *)s + 4);
    else
        p2 = (char *)s + 4;
    void *n = blueprint->GetMaterialName();
    void *p3;
    if (*(unsigned int *)((char *)n + 0x18) >= 8)
        p3 = *(void **)((char *)n + 4);
    else
        p3 = (char *)n + 4;
    void *op = Renderer::ISubmissionOperation::Create(4, p3, p2, 0);
    Renderer::SubmissionGroup *g = reinterpret_cast<Renderer::SubmissionGroup *>(queue.AddGroup());
    Renderer::SubmissionStage *st = reinterpret_cast<Renderer::SubmissionStage *>(g->AddClass());
    st->AddOperation(op);
    void *d = Renderer::CreateAffinityDirective(0, 0);
    st->AddAffinityDirective(d);
    int v = (int)reinterpret_cast<Stub *>(blueprint)->GetDword_0x2C0();
    int off;
    if (v != 0)
        off = v - 8;
    else
        off = 0;
    void **vt = *(void ***)&queue;
    void *r = reinterpret_cast<GraphicsStructures::VbaseObj *>((char *)off + 4)->Vf4();
    ((void(__thiscall *)(void *, void *))vt[1])(&queue, r);
    return true;
}
