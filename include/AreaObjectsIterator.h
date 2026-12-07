#pragma once

#include <TargetIterator.h>

class CCObject;

class AreaObjectsIterator : public TargetIterator
{
  public:
    typedef int(__cdecl *CandidateFilter)(void *);
    AreaObjectsIterator(unsigned int referenceId, CandidateFilter filter);
    virtual ~AreaObjectsIterator();
    virtual unsigned char IsCandidate(CCObject *object);
    virtual void CollectCandidates(void *outObjects);
    static bool __cdecl LessByScreenX(CCObject *a, CCObject *b);
    CandidateFilter filter;
};
