// Candidate for 0x007C4C30 TargetIterator::TargetIterator. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TargetIterator {
public:
    TargetIterator(void* searcher);
    virtual ~TargetIterator();
    virtual bool IsCandidate(void* object) = 0;
    virtual void CollectCandidates(void* outObjects) = 0;
    void* unk4;
};

// FUNCTION: 0x007C4C30
TargetIterator::TargetIterator(void* searcher)
{
    unk4 = searcher;
}
