#include <windows.h>

class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw() {}
    virtual void v1();
    bool SetRefCountMode(unsigned int mode) throw();
};

struct RcObj;
struct RcVt {
    void (__fastcall *f0)(RcObj*) throw();
    void (__fastcall *f1)(RcObj*, int) throw();
};
struct RcObj {
    int unk0, unk4;
    RcVt* vt;
};
__declspec(nothrow) __forceinline void AddRef(RcObj* p) { p->vt->f0(p); }
__declspec(nothrow) __forceinline void Release(RcObj* p) { p->vt->f1(p, 0); }
struct RcPtr { RcObj* volatile p; };
struct Counted {
    int unk0, unk4;
    LONG rc;
};
struct ArgVal {
    unsigned char type;
    char pad[15];
    void Free() throw();
};

class GFxTask : public GRefCountBaseImpl {
public:
    volatile int unk10, unk14;
    GFxTask() throw() : unk10(0x20001), unk14(0) { SetRefCountMode(1); }
    virtual void v1() = 0;
    virtual ~GFxTask() throw() {}
};

class GFxLoadXMLTask : public GFxTask {
public:
    RcObj* unk18;
    Counted* unk1C;
    Counted* unk20;
    RcObj* unk24;
    int unk28;
    GFxLoadXMLTask(RcObj* p1, Counted** p2, Counted** p3, int w0, int w1, int w2, int w3, RcPtr p8);
    virtual void v1();
    virtual ~GFxLoadXMLTask() throw() {}
};

// Initializes an XML load task and acquires its referenced objects.
// FUNCTION: 0x0094F800
GFxLoadXMLTask::GFxLoadXMLTask(RcObj* p1, Counted** p2, Counted** p3, int w0, int w1, int w2, int w3, RcPtr p8)
{
    ArgVal& p4 = *(ArgVal*)&w0;
    if (p1) AddRef(p1);
    unk18 = p1;
    unk1C = *p2;
    InterlockedExchangeAdd(&unk1C->rc, 1);
    unk20 = *p3;
    InterlockedExchangeAdd(&unk20->rc, 1);
    RcObj* q = p8.p;
    if (q) {
        AddRef(q);
        q = p8.p;
    }
    unk24 = q;
    unk28 = 0;
    if (q) Release(q);
    if (p4.type >= 5) p4.Free();
}







