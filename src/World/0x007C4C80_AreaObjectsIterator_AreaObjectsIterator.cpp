// Candidate for 0x007C4C80 AreaObjectsIterator::~AreaObjectsIterator. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TargetIterator {
public:
    virtual ~TargetIterator();
    virtual bool IsCandidate(void* object) = 0;
    virtual void CollectCandidates(void* outObjects) = 0;
};

class AreaObjectsIterator : public TargetIterator {
public:
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(void* object);
    virtual void CollectCandidates(void* outObjects);
};

// FUNCTION: 0x007C4C80
AreaObjectsIterator::~AreaObjectsIterator() {}
