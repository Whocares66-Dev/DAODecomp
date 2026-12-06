#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include <utility>

using ECBase::ECString;
using SmartData::Attribute;

typedef std::pair<int, int> Resolution;

// FUNCTION: 0x005E1070 std::vector<Attribute<ECString> >::resize
template __declspec(noinline) void std::vector<Attribute<ECString> >::resize(size_type);

// FUNCTION: 0x005E1310 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E34E0 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(const ECBase::ECDynArray<Attribute<int> > &);

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Attribute<ECString> > &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

// FUNCTION: 0x005E3560 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(unsigned int);

// FUNCTION: 0x005E35D0
template <> inline __declspec(noinline) void ECBase::ECDynArray<Attribute<ECString> >::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<Attribute<ECString> >().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<Attribute<ECString> >::*const g_emit_AttrECString_Clear)(bool) =
    &ECBase::ECDynArray<Attribute<ECString> >::Clear;

// FUNCTION: 0x005E36C0 ECBase::ECDynArray<std::pair<int,int>>::ECDynArray
template ECBase::ECDynArray<Resolution>::ECDynArray(unsigned int);

// FUNCTION: 0x005E3D00 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(unsigned int);
