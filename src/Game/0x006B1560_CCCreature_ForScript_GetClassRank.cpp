#include "SmartData/Attribute.h"
#include "CCCreature.h"
#include "ClassRank.h"

template<> inline __declspec(noinline) void std::vector<ClassRank*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline ECBase::ECDynArray<ClassRank*>::~ECDynArray() {}

// FUNCTION: 0x006B1560
int CCCreature::ForScript_GetClassRank(int classId)
{
    ECBase::ECDynArray<ClassRank*> list(*classRanks.GetValueAddress());
    ClassRank** first = static_cast<ClassRank** volatile&>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count) {
        ClassRank* p = *(first && i < (unsigned int)(list.RawLast() - first)
            ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
            : &ECBase::ECDynArray<ClassRank*>::s_default);
        if (!p) {
            ++i;
            continue;
        }
        if (p->classId.Get() == (unsigned int)classId) {
            int r = (int)p->rank.Get();
            return r;
        }
        ++i;
    }
    return 0;
}
