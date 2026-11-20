// Candidate for 0x009270F0 FUN_009270F0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Callee at 0x009265F0 (unnamed): a thiscall on the object at +0, two stack arguments.
class Target {
public:
    void FUN_009265F0(unsigned int a, void* b);
};

// Holds a pointer to a Target at +0 and an unsigned value at +4.
// Forwards its argument together with the value at +4 to the Target.
class Holder {
public:
    Target* target;   // +0
    unsigned int val; // +4
    void FUN_009270F0(void* p);
};

// FUNCTION: 0x009270F0
void Holder::FUN_009270F0(void* p)
{
    target->FUN_009265F0(val, p);
}
