// Candidate for 0x0079C6B0 CreaturePropertySimple::SetBase.

class CreaturePropertyTarget {
public:
    int pad0[8];      // +0x00 .. +0x1F
    bool flag;        // +0x20
};

class CreaturePropertySimple {
public:
    int pad0[0x11];   // +0x00 .. +0x43
    CreaturePropertyTarget* target;  // +0x44
    int pad1;         // +0x48
    float base;       // +0x4C
    void SetBase(float value);
};

// FUNCTION: 0x0079C6B0
void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    CreaturePropertyTarget* t = target;
    if (t != 0) {
        t->flag = true;
    }
}
