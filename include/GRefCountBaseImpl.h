#pragma once
#include <windows.h>
class GRefCountImpl;
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    GRefCountBaseImpl(GRefCountImpl* a, GRefCountImpl* b);
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode);
    void AddRef();
    union { int unk4; volatile LONG refCount; };
    int unk8;
    int* unkC;
};
