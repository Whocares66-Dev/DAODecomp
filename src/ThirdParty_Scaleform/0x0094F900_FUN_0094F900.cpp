// best attempt, score 49 (0 = match), Claude Sonnet (subscription): score 49, 170 bytes (size right), first diff +0x9. Needs throw() on all callees/dtors (scaleform built without EH) and a 16-byte by-value struct param (flag byte; FUN_00983360(&s) if flag>4) to avoid EH/GS. Remaining diffs: (1) original stores GFxTask vftable and [0x10]=0x20001 BEFORE push 1/mov ecx,esi of SetRefCountMode; mine schedules them after (tried ctor body vs init list). (2) param d (last stack arg, ref-counted ptr) is reloaded from [esp+0x28] into ecx for each use (no callee-saved reg, ecx used directly as this for the vcalls) whereas mine keeps it in edi; tried reference, volatile, loop-local copy, no effect or worse. (3) cmp flag,5/jb vs cmp 4/jbe (cosmetic from >4 vs >=5; try unsigned compare forms). Suspect the d-handling is an inlined GPtr copy/AddRef helper taking its arg by reference/memory.
#include <windows.h>

struct GFxString16;
void __fastcall FUN_00983360(GFxString16*) throw();

struct GRefCountBaseImpl {
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode) throw();
    int unk4, unk8, unkC;
};

struct GFxRCObj;
struct GFxRCVt {
    void (__thiscall *addref)(GFxRCObj*) throw();
    void (__fastcall *second)(GFxRCObj*, int) throw();
};
struct GFxRCObj {
    int unk0, unk4;
    GFxRCVt* vt;
};
struct GFxRCInner { int unk0, unk4; long refs; };

struct GFxString16 {
    unsigned char flag;
    int a, b, c;
};

struct GFxTask : GRefCountBaseImpl {
    volatile int unk10; volatile int unk14;
    virtual ~GFxTask() throw();
    GFxTask() throw() : unk10(0x20001) { unk14 = 0; SetRefCountMode(1); }
};

struct GFxLoadCSSTask : GFxTask {
    GFxRCObj* p18;
    GFxRCInner* p1C;
    GFxRCInner* p20;
    GFxRCObj* p24;
    int unk28;
    GFxLoadCSSTask(GFxRCObj* a, GFxRCInner** b, GFxRCInner** c, GFxString16 s, GFxRCObj* volatile d) throw();
    virtual ~GFxLoadCSSTask() throw();
};

// Constructs a CSS loading task and retains its input objects.
// FUNCTION: 0x0094F900
GFxLoadCSSTask::GFxLoadCSSTask(GFxRCObj* a, GFxRCInner** b, GFxRCInner** c, GFxString16 s, GFxRCObj* volatile d) throw()
{
    if (a) a->vt->addref(a);
    p18 = a;
    p1C = *b;
    InterlockedExchangeAdd(&p1C->refs, 1);
    p20 = *c;
    InterlockedExchangeAdd(&p20->refs, 1);
    GFxRCObj* t = d; if (t) { t->vt->addref(t); t = d; }
    p24 = t;
    unk28 = 0;
    if (t) t->vt->second(t, 0);
    if (s.flag >= 5) FUN_00983360(&s);
}







