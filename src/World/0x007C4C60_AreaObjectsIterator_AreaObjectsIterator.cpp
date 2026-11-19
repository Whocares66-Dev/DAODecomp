class TargetIterator {
public:
    TargetIterator(unsigned int searcher);
    virtual ~TargetIterator();
    virtual bool IsCandidate(void* object) = 0;
    virtual void CollectCandidates(void* outObjects) = 0;
    int unk4;
};

class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(void* object);
    virtual void CollectCandidates(void* outObjects);
    void* filter;
};

__declspec(noinline) TargetIterator::TargetIterator(unsigned int searcher) { unk4 = searcher; }

// FUNCTION: 0x007C4C60
AreaObjectsIterator::AreaObjectsIterator(unsigned int referenceId, void* filter)
    : TargetIterator(referenceId), filter(filter)
{
}
