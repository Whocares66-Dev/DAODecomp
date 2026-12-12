#pragma once

#include "TargetIterator.h"

class AreaObjectsIterator : public TargetIterator
{
  public:
    typedef int(__cdecl *CandidateFilter)(CCObject *);
    AreaObjectsIterator(unsigned int referenceId, CandidateFilter filter);
    virtual ~AreaObjectsIterator();
    virtual unsigned char IsCandidate(CCObject *object);
    virtual void CollectCandidates(ECBase::ECDynArray<CCObject *> *outObjects);
    static bool __cdecl LessByScreenX(CCObject *a, CCObject *b);
    CandidateFilter filter;
};

// Free functions defined in AreaObjectsIterator.cpp, declared here once for all users.
namespace Math
{
class Vector4f;
} // namespace Math

unsigned char IsObjectOnScreen(::CCObject *, const ::Math::Vector4f *, int, int);
