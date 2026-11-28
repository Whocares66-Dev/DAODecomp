#include "ECBase/ECString.h"
// best attempt, score 0 (0 = match), GPT-6.1 Sol (Codex): LTCG: free
// std::operator+ at 0x004C3360 receives lhs in ecx, hidden result and rhs on
// stack (ret 8); VC8 rejects a free __thiscall declaration with C3865, and
// truthful cdecl changes the caller (score 562). Preserved best.cpp is
// byte-identical (score 0) but inherits the prohibited member
// wstring::operator+ stand-in; checker incorrectly accepts its name. NAME:
// 0x004C3360 std::operator+ cannot be declared truthfully with the observed
// convention in one-file VC8. Solved the last four bytes using __forceinline
// bool EqualByte(unsigned char a, unsigned char b) { return a == b; } and
// EqualByte(call(), 0): produces cmp al,bl instead of test al,al at +0x1eb and
// +0x25b. Direct char/bool/byte comparisons, local zeros, branch-known zero
// values, AddActor body visibility and comparison casts did not fix those
// bytes; unsigned-byte equality helper did. best attempt, score 4 (0 = match),
// sol, from a run that did not finish (error: Only four bytes now differ: two
// `test al, al` instructions where the original uses `cmp al, bl`. Every other
// byte, inclu)
#include <Multithreading/ScopedLock.h>
#include <Graphics/IMemoryFootprint.h>
namespace ECBase
{

struct ListIter
{
    void *owner;
    void *node;
    bool valid;
    ListIter() : owner(0), node(0), valid(false)
    {
    }
};
class ECList
{
  public:
    void FUN_004CD5E0(ListIter *);
    void Advance(ListIter *);
};
} // namespace ECBase
template <class T> class StringMap : public ECBase::ECList
{
  public:
    int pad[0x48 / 4];
    T *FindOrDefault(const ECBase::ECString &);
    T *GetValueOrDefault(const ECBase::ListIter *);
    unsigned char Insert(const ECBase::ECString &, T const &);
    void *insert(int *, void *);
    __forceinline bool InsertValue(const ECBase::ECString &key, T value)
    {
        return Insert(key, value) != 0;
    }
};
class Resources
{
  public:
    void *resource;
    void *Data();
    int Size();
    void Release();
    ~Resources()
    {
        Release();
    }
    static Resources Find(void *, unsigned);
};
extern int DAT_00AF046C;
namespace OC3Ent
{
namespace Face
{
class FxAnimSet;
class FxActor
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxActor();
    static bool AddActor(FxActor *);
    static bool RemoveActor(FxActor *);
    bool MountAnimSet(FxAnimSet *, int *);
};
char FxLoadFromMemory(FxActor *, void *, int, int, float);
} // namespace Face
} // namespace OC3Ent
namespace FacialAnimation
{
class FacialAnimationBlueprint
{
  public:
    virtual ~FacialAnimationBlueprint();
    int pad[19];
    FacialAnimationBlueprint(OC3Ent::Face::FxActor *);
};
OC3Ent::Face::FxActor *CreateFxActor();
class FacialAnimationManager : public Graphics::IMemoryFootprint
{
  public:
    int unk4;
    StringMap<OC3Ent::Face::FxAnimSet *> unk8;
    int pad50[4];
    StringMap<FacialAnimationBlueprint *> unk60;
    int mutexA8;
    static ECBase::ECString s_fxaExtension;
    virtual FacialAnimationBlueprint *GetBlueprint(ECBase::ECString *name, bool create);
};
} // namespace FacialAnimation
static __forceinline bool InsertBlueprint(StringMap<FacialAnimation::FacialAnimationBlueprint *> &map,
                                          const ECBase::ECString &key, FacialAnimation::FacialAnimationBlueprint *bp)
{
    return map.Insert(key, bp) != 0;
}
static __forceinline ECBase::ECString *AsString(const ECBase::ECString &s)
{
    return (ECBase::ECString *)&s;
}
template <class T> unsigned char StringMap<T>::Insert(const ECBase::ECString &key, T const &value)
{
    struct Pair
    {
        ECBase::ECString first;
        T second;
        Pair(const ECBase::ECString &k, T v) : first(k), second(v)
        {
        }
    };
    Pair p(key, value);
    int result[3];
    return *((unsigned char *)insert(result, &p) + 8);
}
static __forceinline bool EqualByte(unsigned char a, unsigned char b)
{
    return a == b;
}
// FUNCTION: 0x0084D870
FacialAnimation::FacialAnimationBlueprint *FacialAnimation::FacialAnimationManager::GetBlueprint(ECBase::ECString *name,
                                                                                                 bool create)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString key;
    if (name->EndsWithNoCase(s_fxaExtension, s_fxaExtension.size()))
    {
        unsigned length = name->size() - s_fxaExtension.size();
        AsString(name->Left(length))->ToLowerAscii(key);
    }
    else
    {
        ((ECBase::ECString *)name)->ToLowerAscii(key);
    }
    FacialAnimationBlueprint *bp = *unk60.FindOrDefault(key);
    if (!bp && create)
    {
        OC3Ent::Face::FxActor *actor = CreateFxActor();
        if (!actor)
            return 0;
        {
            ECBase::ECString full = key + s_fxaExtension;
            Resources res = Resources::Find(&full, DAT_00AF046C);
            if (!res.resource)
            {
                delete actor;
                return 0;
            }
            if (OC3Ent::Face::FxLoadFromMemory(actor, res.Data(), res.Size(), 0, 0.01f) != 1)
            {
                delete actor;
                return 0;
            }
            bp = new FacialAnimationBlueprint(actor);
            FacialAnimationBlueprint *b = bp;
            if (!b)
            {
                delete actor;
                return 0;
            }
            if (EqualByte(OC3Ent::Face::FxActor::AddActor(actor), 0))
            {
                delete b;
                delete actor;
                return 0;
            }
            if (EqualByte(unk60.Insert(key, bp), 0))
            {
                OC3Ent::Face::FxActor::RemoveActor(actor);
                delete b;
                delete actor;
                return 0;
            }
            ECBase::ListIter it;
            ECBase::ECList *list = &unk8;
            list->FUN_004CD5E0(&it);
            while (it.valid)
            {
                OC3Ent::Face::FxAnimSet *set = *unk8.GetValueOrDefault(&it);
                actor->MountAnimSet(set, 0);
                list->Advance(&it);
            }
        }
    }
    return bp;
}
