#pragma once

class CCObject;

class TargetIterator
{
  public:
    TargetIterator(void *searcher);
    virtual ~TargetIterator();
    virtual bool IsCandidate(CCObject *object) = 0;
    virtual void CollectCandidates(void *outObjects) = 0;
    int StepSortedTarget(int step);
    int unk4;
};
