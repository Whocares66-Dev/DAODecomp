#include "GRefCountBaseImpl.h"
class GLock {
public:
    GLock(unsigned int spinCount) throw();
    void Lock() throw();
    void Unlock() throw();
    int pad[5];
};
class GMutex {
public:
    GMutex(bool recursive, bool b) throw();
    int pad[7];
};
class GWaitCondition {
public:
    GWaitCondition() throw();
    int pad[1];
};
class MovieDefImpl : public GRefCountBaseImpl {
public:
    char pad10[0xc];
    int* unk1C;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual int GetV34() throw();
};
struct GPtrMovieDef {
    MovieDefImpl* p;
    __forceinline GPtrMovieDef(MovieDefImpl* x) throw() { if (x) x->AddRef(); p = x; }
    __forceinline MovieDefImpl* operator->() const { return p; }
};
struct UnknownOwner {
    int unk0;
    int unk4;
    GLock lock;
    unsigned char unk1C;
    int unk20;
    UnknownOwner() throw();
    __forceinline void SetUnk20(int v) throw() { lock.Lock(); unk20 = v; lock.Unlock(); }
};
class BindTaskData : public GRefCountBaseImpl {
public:
    GPtrMovieDef movieDef;
    int unk14;
    int unk18;
    UnknownOwner owner;
    int unk40, unk44, unk48;
    GLock lock4C;
    int unk60, unk64, unk68, unk6C;
    GMutex mutex;
    GWaitCondition cond;
    int unk90, unk94;
    char unk98;
    BindTaskData(MovieDefImpl* def, int a, int b, bool c) throw();
    virtual ~BindTaskData() throw();
};
// Initializes movie binding state, synchronization objects, and optional resource counters.
// FUNCTION: 0x00919AA0
BindTaskData::BindTaskData(MovieDefImpl* def, int a, int b, bool c) throw()
    : movieDef(def), unk14(a), unk40(0), unk44(0), unk48(0), lock4C(0),
      unk60(0), unk64(0), unk68(0), mutex(true, false)
{
    SetRefCountMode(1);
    owner.SetUnk20(a);
    unk18 = b;
    unk98 = 0; unk90 = 0; unk94 = 0; unk6C = 0;
    if (c) {
        unk90 = movieDef->GetV34();
        unk94 = movieDef->unk1C[9];
        // (owner member ctor is implicit)
    }
}


