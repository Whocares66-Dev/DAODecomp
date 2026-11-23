#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <windows.h>
namespace ECMemory { void operator_delete(void* p) throw(); }
void operator delete(void* p) throw();
namespace Graphics {
struct SamplerText {
    int pad[7];
    ~SamplerText() throw() { if ((unsigned)pad[6] >= 16) operator delete((void*)pad[1]); }
};
struct SamplerName {
    int alloc;
    union { void* ptr; char buf0; volatile unsigned char unk18; };
    int pad[3];
    union { unsigned int size; volatile unsigned int unk28; };
    union { unsigned int res; volatile unsigned int unk2c; };
    ~SamplerName() { if (res >= 0x10) ECMemory::operator_delete(ptr); res = 0xf; size = 0; buf0 = 0; }
};
}
namespace Graphics {

class MaterialArtParameter : public IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter() {}
    virtual int GetType();
    virtual void SetStage(unsigned short);
    virtual void SetSamplerName(void*);
    virtual void SetDefault(void*);
    virtual void SetMin(void*);
    virtual void SetMax(void*);
    virtual bool Validate();

    union { bool unk4; bool flag4; };
    int unk8;
    bool unkC;
};
class MaterialArtTexture : public MaterialArtParameter {
public:
    MaterialArtTexture();
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(int*, int*);
    virtual int GetType();
    virtual void SetStage(unsigned short);
    virtual void SetSamplerName(void*);
    virtual void SetDefault(void*);
    virtual bool Validate();
    virtual int HasSameStage(void*);
    void* GetDefaultName();
    unsigned short GetStage();
    union { unsigned short stage; unsigned short unk10; };
    SamplerName samplerName;
    unsigned int unk30;
    static int s_invalidId;
};
}


