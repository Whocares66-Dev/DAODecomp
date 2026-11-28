#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <vector>
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading
{
}
namespace std
{
template <>
void vector<Multithreading::SynchSafePointer<void> >::push_back(const Multithreading::SynchSafePointer<void> &v);
}
namespace Math
{
struct Vector4f
{
    int v[4];
    Vector4f(bool unitW);
};
} // namespace Math
struct Vector3
{
    float x, y, z;
    Vector3() : x(0), y(0), z(0)
    {
    }
    static const Vector3 &Zero()
    {
        static Vector3 s_vector;
        return s_vector;
    }
};
namespace ECBase
{

template <class T> struct ECDynArray
{
    static ECDynArray s_default;
    int unk0;
    T *first;
    T *last;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    const T &At(unsigned i) const
    {
        if (i < size())
            return first[i];
        return *(const T *)&s_default;
    }
};
} // namespace ECBase
namespace GraphicsStructures
{
struct ObjectNodeBlueprint
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual bool IsMesh();
    virtual bool IsB();
    virtual bool IsC();
    virtual bool IsD();
    virtual bool IsE();
    virtual bool IsF();
    virtual bool IsG();
    virtual bool IsH();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual bool IsChildren();
    virtual bool IsI();
    virtual void f26();
    virtual void *GetMesh();
    virtual void f28();
    virtual void *GetC1();
    virtual void *GetD();
    virtual void *GetE();
    virtual void *GetF();
    virtual void *GetG();
    virtual void *GetH();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void *GetK();
    void ComputeBindMatrices(const Math::Vector4f &r, const Vector3 &p);
};
typedef ObjectNodeBlueprint Node;
struct Mgr
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual Multithreading::SynchSafePointer<void> Create(const ECBase::ECString *s, int a);
    static Mgr *__cdecl Get();
};
struct Blueprint
{
    char pad0[0x24];
    ECBase::ECDynArray<ECBase::ECString> names;
    char pad1[0x34 - 0x30];
    std::vector<Multithreading::SynchSafePointer<void> > syncs;

    Node *node;
    int unk48;
    int unk4c;
    char pad4[0x60 - 0x50];
    int unk60;
    int unk64;
    void *unk68;
};
struct Handle
{
    Blueprint *GetDword_0x0();
};
class ModelHierarchyReader
{
  public:
    char pad0[0x20];
    int unk20;
    bool FinishBlueprint(Handle *h);
    bool VisitChildNodeAndFinish(void *node);
    bool VisitChildNode(void *node);
    bool VisitLightProbeNode(void *probeNode);
    bool VisitNodeChildren(void *node);
    bool VisitMeshNode(void *node);
};
} // namespace GraphicsStructures
namespace FacialAnimation
{
struct FacialAnimationManager
{
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void *GetBlueprint(void *p, bool create);
    static FacialAnimationManager *__cdecl Get();
};
} // namespace FacialAnimation
using namespace GraphicsStructures;

// FUNCTION: 0x00596540
bool ModelHierarchyReader::FinishBlueprint(Handle *h)
{
    h->GetDword_0x0()->unk48 = unk20;
    unsigned i;
    int off;
    for (i = 0, off = 0;; ++i, off += 0x1c)
    {
        ECBase::ECDynArray<ECBase::ECString> &a = h->GetDword_0x0()->names;
        if (!(i < a.size()))
            break;
        Mgr *m = Mgr::Get();
        ECBase::ECDynArray<ECBase::ECString> &b = h->GetDword_0x0()->names;
        const ECBase::ECString *e;
        if (i < b.size())
            e = (const ECBase::ECString *)((char *)*(ECBase::ECString *volatile *)&b.first + off);
        else
            e = (const ECBase::ECString *)&ECBase::ECDynArray<ECBase::ECString>::s_default;
        Multithreading::SynchSafePointer<void> s = m->Create(e, unk20);
        if (s.target)
        {
            std::vector<Multithreading::SynchSafePointer<void> > *v =
                (std::vector<Multithreading::SynchSafePointer<void> > *)((char *)h->GetDword_0x0() + 0x34);
            v->push_back(s);
        }
    }
    if (h->GetDword_0x0()->unk60)
    {
        FacialAnimation::FacialAnimationManager *fm = FacialAnimation::FacialAnimationManager::Get();
        bool create = true;
        void *r = fm->GetBlueprint((char *)h->GetDword_0x0() + 0x4c, create);
        h->GetDword_0x0()->unk68 = r;
    }
    Node *n = h->GetDword_0x0()->node;
    if (n->IsMesh())
    {
        VisitMeshNode(n->GetMesh());
    }
    else if (n->IsB())
    {
        VisitNodeChildren(n);
    }
    else if (n->IsC())
    {
        VisitChildNode(n->GetC1());
    }
    else if (n->IsD())
    {
        VisitChildNode(n->GetD());
    }
    else if (n->IsE())
    {
        VisitLightProbeNode(n->GetE());
    }
    else if (n->IsF())
    {
        VisitChildNodeAndFinish(n->GetF());
    }
    else if (n->IsI())
    {
        VisitChildNode(n->GetK());
    }
    else if (n->IsG())
    {
        VisitChildNode(n->GetG());
    }
    else if (n->IsH())
    {
        VisitChildNode(n->GetH());
    }
    else if (n->IsChildren())
    {
        VisitNodeChildren(n);
    }
    h->GetDword_0x0()->node->ComputeBindMatrices(Math::Vector4f(true), Vector3::Zero());
    return true;
}
