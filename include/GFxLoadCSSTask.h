#pragma once

#include <windows.h>

struct GFxString16;
struct Ref;
struct Data;

class GRefCountBaseImpl {
public:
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

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

class GFxTask : public GRefCountBase<GFxTask> {
public:
    volatile int unk10; volatile int unk14;
    virtual ~GFxTask() throw();
    virtual void FUN_009524F0() = 0;
    virtual void vf08();
    GFxTask() throw() : unk10(0x20001) { unk14 = 0; SetRefCountMode(1); }
};

class GFxLoadCSSTask : public GFxTask {
public:
    GFxLoadCSSTask(GFxRCObj* a, GFxRCInner** b, GFxRCInner** c, GFxString16 s, GFxRCObj* volatile d) throw();
    virtual ~GFxLoadCSSTask() throw();
    virtual void FUN_009524F0();
    union { GFxRCObj* p18; Data* unk18; };
    union { GFxRCInner* p1C; Ref* unk1C; };
    union { GFxRCInner* p20; Ref* unk20; };
    union { GFxRCObj* p24; void** unk24; };
    volatile LONG unk28;
};

