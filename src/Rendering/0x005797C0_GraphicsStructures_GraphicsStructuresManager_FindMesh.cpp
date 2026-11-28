#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"           // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase
{
}
namespace Graphics
{
class IMeshObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual ECBase::ECString *vf0C();
};
} // namespace Graphics
namespace Multithreading
{
}
typedef Multithreading::SynchSafePointer<Graphics::IMeshObject> MeshElem;
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    static T s_default;
    int unk0;
    T *first;
    T *last;
    int unkC;
    __forceinline int size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < (unsigned)size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T *at(unsigned i)
    {
        if (first == 0 || i >= (unsigned)size())
            return &s_default;
        return &(*this)[i];
    }
};
} // namespace ECBase
namespace GraphicsStructures
{
class GraphicsStructuresManager
{
  public:
    char pad0[0x58];
    ECBase::ECDynArray<MeshElem> list58;
    char pad1[0x20];
    int mutex88;
    __forceinline MeshElem *At(unsigned i)
    {
        return list58.at(i);
    }
    MeshElem FindMesh(void *name);
};
} // namespace GraphicsStructures
// FUNCTION: 0x005797C0
MeshElem GraphicsStructures::GraphicsStructuresManager::FindMesh(void *name)
{
    Multithreading::ScopedLock lock(&mutex88, false);
    lock.Lock(-1);
    unsigned count = list58.size();
    unsigned i = 0;
    if (i < count)
    {
        do
        {
            if (At(i)->target != 0)
            {
                if (At(i)->target != 0)
                {
                    if (At(i)->Get()->vf0C()->EqualsNoCase((ECBase::ECString *)name))
                    {
                        MeshElem local(*At(i));
                        local.MakeStrong();
                        return local;
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return MeshElem((void *)0);
}
