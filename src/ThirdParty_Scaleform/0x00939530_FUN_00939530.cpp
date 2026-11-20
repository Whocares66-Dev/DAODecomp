class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};
struct Obj290;
struct Obj290VT { void* a; void (__fastcall *f)(Obj290*, int); };
struct Obj290 { int pad0; int pad4; Obj290VT* vt; };
struct M298 { int x; void FUN_009536D0(); };
struct M278 { int x; void FUN_00924890(); };
struct M274 { int x; void FUN_009357B0(); };
struct M270 { int x; void FUN_009151B0(); };
struct M10 { int x; void FUN_009B5D50(); };

struct Rel { virtual void f0(); virtual void f1(); };
struct Rel2 { int a; Rel* r; };

class GASGlobalContext : public GRefCountBaseImpl {
public:
    virtual ~GASGlobalContext() throw();
    M10 m10;
    char pad14[0x270 - 0x14];
    M270 m270;
    M274 m274;
    M278 m278;
    char pad27c[0x290 - 0x27C];
    Obj290* o290;
    char pad294[4];
    M298 m298;
};

// FUNCTION: 0x00939530
GASGlobalContext::~GASGlobalContext() throw()
{
    m298.FUN_009536D0();
    if (o290) o290->vt->f(o290, 0);
    m278.FUN_00924890();
    m274.FUN_009357B0();
    m270.FUN_009151B0();
    m10.FUN_009B5D50();
}
