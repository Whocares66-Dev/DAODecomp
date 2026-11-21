#include "TargetIterator.h"  // verified class header (tools/adopt.py)


class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(void* object);
    virtual void CollectCandidates(void* outObjects);
    bool (*filter)(void*);
};

// FUNCTION: 0x007C4C90
bool AreaObjectsIterator::IsCandidate(void* object)
{
    return filter(object);
}
