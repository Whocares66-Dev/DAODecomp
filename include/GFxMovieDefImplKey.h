#pragma once

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    void AddRef();
    bool SetRefCountMode(unsigned int);
    virtual ~GRefCountBaseImpl() throw();
    int unk4;
    int unk8;
    int unkC;
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual void f0();
        virtual void f1(void*);
        virtual void vfunction2(void*);
    };
    DataInterface* interfacePtr;
    void* key;
};

class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey> {
public:
    virtual ~GFxMovieDefImplKey();  // slot 0, 0x009186C0
    __forceinline GFxMovieDefImplKey(GRefCountBaseImpl* a, GRefCountBaseImpl* b) throw();
    static GFxResourceData* FUN_00917EC0(GFxResourceData* out, GRefCountBaseImpl* a, GRefCountBaseImpl* b);
    GRefCountBaseImpl* unk10;
    GRefCountBaseImpl* unk14;
};



