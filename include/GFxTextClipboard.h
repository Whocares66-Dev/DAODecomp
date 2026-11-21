#pragma once
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad4; int pad8; int padC;
    GRefCountBaseImpl();
    void SetRefCountMode(int mode) throw();
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    virtual ~GFxState() throw() {}
    __forceinline GFxState() : unk10(0x17) { SetRefCountMode(1); }
};
struct FUN_0090F140 {
    volatile int value;
    __forceinline void operator=(int v) { value = v; }
    void Clear();
};
class GFxTextClipboard : public GFxState {
public:
    FUN_0090F140 unk14;
    int unk18, unk1C, unk20, unk24;
    virtual ~GFxTextClipboard() throw();
    virtual void vf04(int, int);
    GFxTextClipboard();
};



