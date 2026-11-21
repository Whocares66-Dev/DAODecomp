#pragma once
#include <windows.h>
namespace ECMemory { void operator_delete(void* p) throw(); }
void operator delete(void* p) throw();
namespace std {
struct wstring {
    int pad[7];
    wstring& assign(const wstring& right, unsigned off, unsigned count);
    ~wstring() throw() { if ((unsigned)pad[6] >= 16) operator delete((void*)pad[1]); }
};
struct string {
    int alloc;
    union { void* ptr; char buf0; volatile unsigned char unk18; };
    int pad[3];
    union { unsigned int size; volatile unsigned int unk28; };
    union { unsigned int res; volatile unsigned int unk2c; };
    wstring& assign(const wstring& right, unsigned off, unsigned count);
    ~string() { if (res >= 0x10) ECMemory::operator_delete(ptr); res = 0xf; size = 0; buf0 = 0; }
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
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
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual int GetType();
    virtual void SetStage(unsigned short);
    virtual void SetSamplerName(void*);
    virtual void SetDefault(void*);
    virtual bool Validate();
    virtual int HasSameStage(void*);
    void* GetDefaultName();
    unsigned short GetStage();
    union { unsigned short stage; unsigned short unk10; };
    std::string samplerName;
    unsigned int unk30;
    static int s_invalidId;
};
}


