// Candidate for 0x0079C480 CreaturePropertyAttribute::ClearModified. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreatureProperty {
public:
    int pad0[11];
    float minimum;
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
    void ClearModified();
};

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

class CreaturePropertySimple : public CreatureProperty {
public:
    int pad1[4];
    float base;
    float baseAsCleared;
    void ClearModified();
};

__declspec(noinline) void CreaturePropertySimple::ClearModified() {
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    float modifier;      // +0x54
    float modifierAsCleared; // +0x58
    void ClearModified();
};

// FUNCTION: 0x0079C480
void CreaturePropertyAttribute::ClearModified()
{
    CreaturePropertySimple::ClearModified();
    modifierAsCleared = modifier;
}
