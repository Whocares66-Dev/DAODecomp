// Candidate for 0x0091D2B0 FUN_0091D2B0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Stand-in class: the function takes `this` in ecx and calls a member step function.
class GFxMovieBindProcess {
public:
    int FUN_0091C8D0();
    void FUN_0091D2B0();
};

// Calls the step at 0x0091C8D0 again for as long as it returns 1.
// FUNCTION: 0x0091D2B0
void GFxMovieBindProcess::FUN_0091D2B0() {
    int r;
    do {
        r = FUN_0091C8D0();
    } while (r == 1);
}
