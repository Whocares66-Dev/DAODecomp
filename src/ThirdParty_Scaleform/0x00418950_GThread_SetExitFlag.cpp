// Candidate for 0x00418950 GThread::SetExitFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GAcquireInterface {
public:
    void FUN_004188F0(unsigned int mask);
    void FUN_00418920(long bits);
};

class GWaitable { public: int pad[6]; };
class GThread : public GWaitable, public GAcquireInterface {
public:
    void SetExitFlag(bool flag);
};

// FUNCTION: 0x00418950
void GThread::SetExitFlag(bool flag)
{
    if (flag)
        FUN_00418920(0x10);
    else
        FUN_004188F0(0xffffffef);
}
