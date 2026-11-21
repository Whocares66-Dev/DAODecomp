#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
    GRefCountBaseImpl() throw();
    void SetRefCountMode(int) throw();
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    __forceinline GFxState() : unk10(0x18) { SetRefCountMode(1); }
    virtual ~GFxState() throw();
};

class GFxTextKeyMap : public GFxState {
public:
    virtual ~GFxTextKeyMap();
    GFxTextKeyMap();
    volatile int unk14, unk18, unk1C;
};


