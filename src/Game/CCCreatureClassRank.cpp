#include "CCCreature.h"
#include "ClassRank.h"

// Defined in src/Data/Attribute.cpp; keeping the body out-of-line here avoids
// VC8's esi/edi register swap in ForScript_GetClassRank.
template <> unsigned int SmartData::Attribute<unsigned int>::Get() const throw();

// FUNCTION: 0x006B1560
int CCCreature::ForScript_GetClassRank(int classId)
{
    ECBase::ECDynArray<ClassRank *> list(*classRanks.GetValueAddress());
    ClassRank **first = static_cast<ClassRank **volatile &>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count)
    {
        ClassRank *p = *(first && i < (unsigned int)(list.RawLast() - first)
                             ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
                             : &ECBase::ECDynArray<ClassRank *>::s_default);
        if (!p)
        {
            ++i;
            continue;
        }
        if (p->classId.Get() == (unsigned int)classId)
        {
            int r = (int)p->rank.Get();
            return r;
        }
        ++i;
    }
    return 0;
}
