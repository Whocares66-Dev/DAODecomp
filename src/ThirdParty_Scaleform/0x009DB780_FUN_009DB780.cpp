// Candidate for 0x009DB780 FUN_009DB780. Check: python tools/daocheck.py <this file>
// Converts two floats to int and forwards them, with a trailing 0, to the object at +0x14.

// Stand-in for the object at +0x14 (its class is not named in the packet).
class ScaleformCalleeStub {
public:
    void FUN_00946840(int a, int b, int c);
};

// Stand-in owner: only the member at +0x14 is used.
class ScaleformOwnerStub {
public:
    char pad0[0x14];
    ScaleformCalleeStub sub;
    void FUN_009DB780(float a, float b);
};

// FUNCTION: 0x009DB780
void ScaleformOwnerStub::FUN_009DB780(float a, float b)
{
    sub.FUN_00946840((int)a, (int)b, 0);
}
