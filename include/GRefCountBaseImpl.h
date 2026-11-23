#pragma once
class GRefCountImpl;
class GRefCountBaseImpl {
public:
    __declspec(nothrow) GRefCountBaseImpl();
    GRefCountBaseImpl(GRefCountImpl* a, GRefCountImpl* b);
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode);
    void AddRef();
    union { int unk4; volatile long refCount; };
    union { int unk8; GRefCountImpl* referenceOps; };
    int* unkC;
};

// These call sites were compiled with a non-throwing declaration.
__forceinline bool SetRefCountModeNoThrow(GRefCountBaseImpl* object, unsigned mode) throw() {
    return object->SetRefCountMode(mode);
}
