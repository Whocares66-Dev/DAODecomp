#include "CCCreature.h"
#include "ClassRank.h"

// Kept separate because the visible Attribute::Get body in CCCreature.cpp
// changes VC8 register allocation in this function.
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
