// Forwards its output argument to the member function of the target, passing this+0x10 and this, and returns the target.
struct Target_009898A0 { void FUN_009876B0(void* a, void* b, int c); };

class Owner_009898A0 {
public:
    char pad0[0x10];
    Target_009898A0* FUN_009898A0(Target_009898A0* param_1, int param_2);
};

// FUNCTION: 0x009898A0
Target_009898A0* Owner_009898A0::FUN_009898A0(Target_009898A0* param_1, int param_2)
{
    param_1->FUN_009876B0((char*)this + 0x10, this, param_2);
    return param_1;
}
