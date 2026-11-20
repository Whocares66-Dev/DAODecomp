// Candidate for 0x004C4BC0 FUN_004C4BC0. Check: python tools/daocheck.py <this file>

void FUN_004C45A0(int param_1, void *param_2);

// Stand-in class for the build only (no name in the exe): forwards its one argument and `this` to FUN_004C45A0.
class Unnamed004C4BC0 {
public:
    void FUN_004C4BC0(int param_1);
};

// FUNCTION: 0x004C4BC0
// Forwards its argument and this to FUN_004C45A0 (cdecl, caller-cleaned); returns with ret 4.
void Unnamed004C4BC0::FUN_004C4BC0(int param_1)
{
    FUN_004C45A0(param_1, this);
}
