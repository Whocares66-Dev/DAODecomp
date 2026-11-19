// Candidate for 0x00672E70 EffectMatcherVector::PushBackMatcher.

struct EffectMatcherEntry {
    void* testFunction;
    int value;
    bool flag;
};

class EffectMatcherVector {
public:
    void PushBack(EffectMatcherEntry* entry);
    void PushBackMatcher(void* testFunction, int value, bool flag);
};

// FUNCTION: 0x00672E70
void EffectMatcherVector::PushBackMatcher(void* testFunction, int value, bool flag)
{
    EffectMatcherEntry e;
    e.testFunction = testFunction;
    e.value = value;
    e.flag = flag;
    PushBack(&e);
}
