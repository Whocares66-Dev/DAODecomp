#pragma once

#include <windows.h>

class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw() {}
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

struct RcPtr { RcObj* volatile p; };

struct Counted {
    int unk0, unk4;
    LONG rc;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxTask : public GRefCountBase<GFxTask> {
public:
    volatile int unk10, unk14;
    GFxTask() throw() : unk10(0x20001), unk14(0) { SetRefCountMode(1); }
    virtual ~GFxTask() throw() {}
    virtual void v1() = 0;
    virtual void vf08();
};

struct ArgVal {
    unsigned char type;
    char pad[15];
    void Free() throw();
};

struct Ref { int unk0, unk4; LONG refs; int unkC; };
struct Data { char pad[16]; Data* unk10; void FUN_0091DDC0(int**, int*); };
struct Callback { virtual void v0(); virtual void v1(int*, Data*); };

class GMemory { public: static void __stdcall Free(void*); };

int** __fastcall FUN_0090F280(int**);

class GFxLoadXMLTask : public GFxTask {
public:
    GFxLoadXMLTask(RcObj* p1, Counted** p2, Counted** p3, int w0, int w1, int w2, int w3, RcPtr p8);
    virtual void v1();
    virtual ~GFxLoadXMLTask() throw() {}
    RcObj* unk18;
    Counted* unk1C;
    Counted* unk20;
    RcObj* unk24;
    LONG unk28;
};
