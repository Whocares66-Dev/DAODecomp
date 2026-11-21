#pragma once

class GRefCountBaseImpl {
public:
 GRefCountBaseImpl();
 bool SetRefCountMode(unsigned int);
 virtual ~GRefCountBaseImpl() throw() {}
 int unk4, unk8, unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl { public: virtual ~GRefCountBase() throw(); };

struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };

struct RefObject { int unk0, unk4; RefOps* ops; };

struct KeyString { int* p; KeyString() throw(); void FUN_0090F6E0(char*); };

class GFxMovieDataDefFileKeyData : public GRefCountBase<GFxMovieDataDefFileKeyData> {
public:
    virtual ~GFxMovieDataDefFileKeyData() throw();
    GFxMovieDataDefFileKeyData(char*, int, int, RefObject*, RefObject*, RefObject*) throw();
    KeyString key;
    RefObject* unk14;
    int unk18, unk1C;
    RefObject* unk20;
    RefObject* unk24;
};



