#include "ECBase/ECHashParams.h"
#include "SmartData/ObserverNotification.h"
void __cdecl operator delete(void *) throw();
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)

namespace ECBase
{

template <class K, class V, class P> class ECHashMap
{
  public:
    ECHashMap(void **a, void **b)
    {
        Init(a, b);
        unk28 = 0;
        unk2C = 0;
    }
    void Init(void **a, void **b);
    ~ECHashMap() throw()
    {
        if (vecFirst != 0)
        {
            ::operator delete(vecFirst);
        }
        vecFirst = 0;
        vecLast = 0;
        vecEnd = 0;
        reinterpret_cast<std::list<int> *>(nodes)->~list();
    }
    ECHashMap &operator=(const ECHashMap &other);
    int unk0;
    int nodes[4]; // List storage initialized by Init; destroyed explicitly above.
    void *vecFirst;
    void *vecLast;
    void *vecEnd;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
};
} // namespace ECBase

namespace SmartData
{
class NamedMemberLookup
{
};
class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    static void MembersFromString(void *src, void *out);
};
} // namespace SmartData

// FUNCTION: 0x004134C0
template <>
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::MembersFromString(void *src, void *out)
{
    typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > Map;
    Map tmp(&out, &src + 1);
    Map *dst = (Map *)out;
    if (dst != &tmp)
    {
        dst->operator=(tmp);
    }
}
