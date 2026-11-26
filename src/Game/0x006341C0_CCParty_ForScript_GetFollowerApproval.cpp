#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "PartyMemberApproval.h"

template<> inline __declspec(noinline) void std::vector<PartyMemberApproval*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline ECBase::ECDynArray<PartyMemberApproval*>::~ECDynArray() {}

// FUNCTION: 0x006341C0
int CCParty::ForScript_GetFollowerApproval(unsigned int key)
{
    ECBase::ECDynArray<PartyMemberApproval*> list(*approval.GetValueAddress());
    PartyMemberApproval** first = static_cast<PartyMemberApproval** volatile&>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count) {
        PartyMemberApproval* p = *(first && i < (unsigned int)(list.RawLast() - first)
            ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
            : &ECBase::ECDynArray<PartyMemberApproval*>::s_default);
        if (!p) {
            ++i;
            continue;
        }
        if (p->objectId.Get() == key) {
            int r = p->approval.Get();
            return r;
        }
        ++i;
    }
    return 0;
}
