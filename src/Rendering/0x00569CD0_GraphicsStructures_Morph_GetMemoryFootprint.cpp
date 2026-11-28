// The SDK and intrin.h use different pointer types for these intrinsics.
#include "ECBase/ECDynArray.h"
#define _interlockedbittestandset morph_intrin_bittestandset
#define _interlockedbittestandreset morph_intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECString.h"
#include <list>
#include "Graphics/IMemoryFootprint.h"
// The pointer-list header retains its own four-word vector layout.
#define vector MorphPointerListVector
#include "Multithreading/SynchSafePointerList.h"
#undef vector
void __cdecl _invalid_parameter_noinfo();
class Stub
{
  public:
    int unk0[2];
    void **first;
    void **last;
    __declspec(noinline) int GetVectorByteSize_0x8();
};
int Stub::GetVectorByteSize_0x8()
{
    if (first == 0)
        return 0;
    return (last - first) * 4;
}
namespace ECBase
{
template <class T> class ECDynArray;

}
template <class V> class StringMap
{
  public:
    typedef std::list<std::pair<const ECBase::ECString, V> > List;
    typedef std::pair<typename List::iterator, bool> Position;
    int pred;
    List nodes;
    int pad10[6];
    ECBase::ECString defaultName;
    V defaultValue;
    __forceinline Position FirstPosition()
    {
        Position pos;
        if (!nodes.empty())
        {
            pos.first = nodes.begin();
            pos.second = true;
        }
        return pos;
    }
    __forceinline V &GetValueOrDefault(const Position &pos)
    {
        if (pos.second)
            return pos.first->second;
        return defaultValue;
    }
    __forceinline const ECBase::ECString &GetKey(const Position &pos)
    {
        if (pos.second)
            return pos.first->first;
        return defaultName;
    }
    __forceinline void Next(Position &pos)
    {
        if (pos.second)
        {
            ++pos.first;
            if (!(pos.first != nodes.end()))
                pos.second = false;
        }
    }
};
namespace GraphicsStructures
{
class Morph : public virtual Multithreading::SynchSafePointerList<Morph>
{
  public:
    class NodeInfo : public Graphics::IMemoryFootprint
    {
      public:
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int *, int *);
        int pad[8];
    };
    virtual ~Morph();
    virtual void GetMemoryFootprint(int *, int *);
    int pad1[5];
    int unk1C;
    int pad2[1];
    StringMap<NodeInfo> info;
    int unk8C;
    ECBase::ECDynArray<ECBase::ECString> v90, vA0;
};
} // namespace GraphicsStructures
// FUNCTION: 0x00569CD0
void GraphicsStructures::Morph::GetMemoryFootprint(int *a, int *volatile b)
{
    int *pa = a;
    *a = 0;
    *b = 0;
    int disp = *(int *)(*(char **)((char *)this + 4) + 4);
    Stub *s = (Stub *)((char *)this + 4 + disp);
    *pa += s->GetVectorByteSize_0x8() + 0x180;
    *pa += unk1C * 2;
    a = 0;
    int localB = 0;
    StringMap<NodeInfo>::Position pos = info.FirstPosition();
    while (pos.second)
    {
        info.GetValueOrDefault(pos).GetMemoryFootprint((int *)&a, &localB);
        *pa += (int)a + info.GetKey(pos).size() * 2;
        *(int *&)b += localB;
        info.Next(pos);
    }

    unsigned cnt = v90.size();
    for (unsigned i = 0; i < cnt; ++i)
        *pa += v90[i].size() * 2;
    cnt = vA0.size();
    for (unsigned i = 0; i < cnt; ++i)
        *pa += vA0[i].size() * 2;
}
