#pragma once

#include <TargetIterator.h>

class CCObject;

class AreaObjectsIterator : public TargetIterator
{
  public:
    AreaObjectsIterator(unsigned int referenceId, void *filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(CCObject *object);
    virtual void CollectCandidates(void *outObjects);
    static bool __cdecl LessByScreenX(void *a, void *b);
    bool (*filter)(void *);
};
