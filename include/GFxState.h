#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
    GRefCountBaseImpl();
    void SetRefCountMode(int mode);
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    virtual ~GFxState() throw();
    GFxState(int stateType);
};




