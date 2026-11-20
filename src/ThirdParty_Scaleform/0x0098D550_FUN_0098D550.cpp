// Candidate for 0x0098D550 FUN_0098D550. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxStub {
public:
    char pad0[0x20];
    int unk20;
    int unk24;
    // 0x0098C6F0 FUN_0098c6f0: a method of the same class, 5 stack arguments (ret 0x14).
    void FUN_0098C6F0(int a1, int a2, int a3, int a4, int a5);
    // Forwards three arguments to FUN_0098C6F0, appending the two fields at +0x24 and +0x20.
    void Forward(int a1, int a2, int a3);
};

// FUNCTION: 0x0098D550
void GFxStub::Forward(int a1, int a2, int a3)
{
    FUN_0098C6F0(a1, a2, a3, unk24, unk20);
}
