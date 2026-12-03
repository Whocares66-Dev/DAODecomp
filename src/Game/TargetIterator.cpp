#include <TargetIterator.h>
#include "AreaObjectsIterator.h" // verified class header (tools/adopt.py)
#include <CCObject.h>
#include <CClientExoApp.h>
#include <ECBase/ECDynArray.h>
#include <algorithm>

// Out of line in the exe (one folded body each).
template __declspec(noinline) bool std::vector<CCObject *>::empty() const;

static __forceinline int Size(ECBase::ECDynArray<CCObject *> &a)
{
    return a.RawFirst() == 0 ? 0 : (int)(a.RawLast() - a.RawFirst());
}

// From src/Game/0x007C4C30_TargetIterator_TargetIterator.cpp
// FUNCTION: 0x007C4C30
TargetIterator::TargetIterator(void *searcher)
{
    unk4 = (int)searcher;
}

// From src/Game/0x007C4C50_TargetIterator_TargetIterator.cpp
// FUNCTION: 0x007C4C50
TargetIterator::~TargetIterator()
{
}

// From src/Game/0x007C52C0_TargetIterator_StepSortedTarget.cpp
// FUNCTION: 0x007C52C0
int TargetIterator::StepSortedTarget(int step)
{
    ECBase::ECDynArray<CCObject *> cands(0);
    CollectCandidates(&cands);
    void **last = (void **)cands.RawLast();
    if ((void **)cands.RawFirst() > last)
        _invalid_parameter_noinfo();
    void **first = (void **)cands.RawFirst();
    if (first > (void **)cands.RawLast())
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, AreaObjectsIterator::LessByScreenX);
    if (!cands.empty())
    {
        CCObject *sel;
        if (unk4 != -1)
            sel = g_clientExoApp->GetObjectById(unk4);
        else
            sel = 0;
        int idx = cands.IndexOf(sel);
        int r;
        if (((idx + step) > 0 ? (idx + step) : 0) < Size(cands) - 1)
            r = ((idx + step) > 0 ? (idx + step) : 0);
        else
            r = Size(cands) - 1;
        int size = Size(cands);
        CCObject **p;
        if (cands.RawFirst() == 0 || (unsigned int)r >= (unsigned int)size)
            p = &ECBase::ECDynArray<CCObject *>::s_default;
        else
        {
            // The checked vector access repeats the size calculation.
            if (!((unsigned int)r < (unsigned int)Size(cands)))
                _invalid_parameter_noinfo();
            p = cands.RawFirst() + r;
        }
        unk4 = (*p)->CGameObject_data.Get();
    }
    else
    {
        unk4 = -1;
    }
    return unk4;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
