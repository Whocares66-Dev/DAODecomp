// Candidate for 0x0079C5B0 DerivedFunctionality::Evaluate.

class CreatureProperties;

class DerivedFunctionality {
public:
    DerivedFunctionality(void *stats, int linkIndex);
    DerivedFunctionality(void *source, void *stats);
    virtual ~DerivedFunctionality();
    float Evaluate();
    int engineLink;
    CreatureProperties *owner;
    bool evaluating;
};

// FUNCTION: 0x0079C5B0
float DerivedFunctionality::Evaluate()
{
    static void *s_engineLinkFunctions[12];
    CreatureProperties *pCVar1 = owner;
    if (pCVar1 != 0 && engineLink < 12 && s_engineLinkFunctions[engineLink] != 0 && !evaluating) {
        evaluating = true;
        float r = ((float (*)(CreatureProperties *))s_engineLinkFunctions[engineLink])(pCVar1);
        evaluating = false;
        return r;
    }
    return 0.0f;
}
