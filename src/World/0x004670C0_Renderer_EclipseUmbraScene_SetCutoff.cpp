#include "Stub.h"
#include <windows.h>

namespace std
{
template <class A, class B> struct pair
{
    pair();
    int pad[3];
};
} // namespace std

namespace Umbra
{
class Object
{
  public:
    void set(int id, bool flag);
};
} // namespace Umbra

namespace Graphics
{
class IRenderableNode
{
  public:
    int pad0[8];
    void *unk20;
    unsigned flags;
    void SyncUmbraProperties(unsigned oldFlags);
    void SetFlags(unsigned f)
    {
        unsigned old = flags;
        flags = f;
        if (f != old)
        {
            SyncUmbraProperties(old);
        }
    }
};
} // namespace Graphics

namespace Core
{
class Core
{
  public:
    __declspec(noalias) void GetVectorRange(Graphics::IRenderableNode **&outBegin, Graphics::IRenderableNode **&outEnd);
};
} // namespace Core

namespace ECBase
{
class ECItem
{
  public:
    virtual void unk0();
    virtual Core::Core *GetCore();
};

class ECList
{
  public:
    void *GetNext_0xC(int *it);
};
} // namespace ECBase

namespace Renderer
{
class EclipseUmbraScene
{
  public:
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[3];
    void *unk10;
    int pad1[13];
    float cutoff;
    bool cutoffEnabled;

    bool ApplyCutoffToNode(Graphics::IRenderableNode *node);
    void SetCutoff(float value, bool force);
};
} // namespace Renderer

float g_cutoffFade;

// FUNCTION: 0x004670C0
void Renderer::EclipseUmbraScene::SetCutoff(float value, bool force)
{
    g_cutoffFade = value;
    if (!cutoffEnabled)
    {
        value = 1.0f;
    }
    if (value == cutoff && !force)
    {
        return;
    }
    cutoff = value;
    Stub *s = ((Stub *)unk10)->GetAddress_0x90();
    std::pair<int, bool> local;
    int *p = ((int *)(s->ListFrontOrDefault(&local)));
    int *node = (int *)*p;
    while (node != 0)
    {
        ECBase::ECItem *item = (ECBase::ECItem *)((char *)node + 4);
        Core::Core *c = item->GetCore();
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        c->GetVectorRange(begin, end);
        while (begin < end)
        {
            if (ApplyCutoffToNode(*begin))
            {
                (*begin)->SetFlags((*begin)->flags | 0x100);
            }
            else
            {
                (*begin)->SetFlags((*begin)->flags & ~0x100u);
                Graphics::IRenderableNode *m = *begin;
                int *puVar2 = (int *)m->unk20;
                if (puVar2 != 0 && *((char *)puVar2 + 0xc) != 0)
                {
                    ((Umbra::Object *)*puVar2)->set(8, !(m->flags & 1) && !(m->flags & 0x10));
                }
            }
            ++begin;
        }
        p = (int *)((ECBase::ECList *)s)->GetNext_0xC(&local.pad[0]);
        node = (int *)*p;
    }
}
