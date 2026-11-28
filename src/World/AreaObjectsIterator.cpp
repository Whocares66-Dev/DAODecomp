#include "AreaObjectsIterator.h"
#include <CCArea.h>
#include <CCObject.h>
#include <CCCreature.h>
#include <CClientExoApp.h>
#include "World.h"
#include <vector>

// Out of line in the exe (one folded body each).
template <> bool std::vector<unsigned int>::empty() const;
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<CCObject *>::push_back(CCObject *const &);

__declspec(noinline) TargetIterator::TargetIterator(void *searcher)
{
    unk4 = (int)searcher;
}

// From src/World/0x007C4C60_AreaObjectsIterator_AreaObjectsIterator.cpp
// FUNCTION: 0x007C4C60
AreaObjectsIterator::AreaObjectsIterator(unsigned int referenceId, void *filter)
    : TargetIterator((void *)referenceId), filter((bool (*)(void *))filter)
{
}

// From src/World/0x007C4C80_AreaObjectsIterator_AreaObjectsIterator.cpp
// FUNCTION: 0x007C4C80
AreaObjectsIterator::~AreaObjectsIterator()
{
}

// From src/World/0x007C4C90_AreaObjectsIterator_IsCandidate.cpp
// FUNCTION: 0x007C4C90
bool AreaObjectsIterator::IsCandidate(CCObject *object)
{
    return filter(object);
}

// From src/World/0x007C4F50_AreaObjectsIterator_LessByScreenX.cpp
// FUNCTION: 0x007C4F50
bool __cdecl AreaObjectsIterator::LessByScreenX(void *a, void *b)
{
    int left = World::ObjectScreenX(static_cast<CCObject *>(a));
    int right = World::ObjectScreenX(static_cast<CCObject *>(b));
    return left < right;
}

// From src/World/0x007C5430_AreaObjectsIterator_CollectCandidates.cpp
// FUNCTION: 0x007C5430
void AreaObjectsIterator::CollectCandidates(void *outObjects)
{
    CCCreature *creature = g_clientExoApp->GetControlledCreature();
    if (creature == 0)
        return;
    CCArea *area = creature->Area();
    if (area == 0)
        return;
    ECBase::ECDynArray<unsigned int> *ids = &area->objectIds;
    if (ids->empty())
        return;
    unsigned int i = 0;
    if (i < ids->size())
    {
        std::vector<CCObject *> *dst = static_cast<std::vector<CCObject *> *>(outObjects);
        do
        {
            CCObject *object = g_clientExoApp->GetObjectById((*ids)[i]);
            if (object != 0 && IsCandidate(object))
            {
                dst->push_back(object);
            }
            ++i;
        } while (i < ids->size());
    }
}
