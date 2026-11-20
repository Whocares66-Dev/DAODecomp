// Candidate for 0x00436140 FUN_00436140. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class FUN_00436140_Obj {
public:
    void FUN_00435730(int);
    void FUN_00436140(int a);
    char pad[0x18];
    int field18;
};

// FUNCTION: 0x00436140
void FUN_00436140_Obj::FUN_00436140(int a) {
    if (field18 == 0) {
        return FUN_00435730(a);
    }
}
