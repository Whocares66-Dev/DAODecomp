#pragma once

namespace ECBase
{
template <class T> class ECDynArray;
}

class CCObject;

class TargetIterator
{
  public:
    TargetIterator(int referenceId);
    virtual ~TargetIterator();
    virtual unsigned char IsCandidate(CCObject *object) = 0;
    virtual void CollectCandidates(ECBase::ECDynArray<CCObject *> *outObjects) = 0;
    int StepSortedTarget(int step);
    int targetId; // starts as the reference object id, then the id of the target StepSortedTarget picked
};
