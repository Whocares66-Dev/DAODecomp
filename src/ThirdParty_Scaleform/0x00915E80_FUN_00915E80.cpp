// Candidate for 0x00915E80 FUN_00915E80. Check: python tools/daocheck.py <this file>

class Obj {
public:
    void Callee(void *p);
    void Func();
};

// FUNCTION: 0x00915E80
void Obj::Func()
{
    --*(int *)((char *)this + 0x24);
    Callee(*(void **)((char *)this + *(int *)((char *)this + 0x24) * 4 + 0x1c));
    *((char *)this + 0x15) = 0;
}
