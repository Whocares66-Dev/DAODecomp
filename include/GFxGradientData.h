#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int baseData[3];
    GRefCountBaseImpl();
    void SetRefCountMode(int mode) throw();
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

namespace GMemory { void __stdcall Free(void* ptr); }

class GFxGradientData : public GRefCountBase<GFxGradientData> {
public:
    unsigned char field_10;
    unsigned char field_11;
    unsigned short field_12;
    union { unsigned int field_14; void* data; };
    float field_18;
    static int vftable;
    virtual ~GFxGradientData() throw();
    void Destroy();
    void FUN_009CEC10(unsigned short value) throw();
    GFxGradientData(unsigned char a, unsigned int b, unsigned char c);
};


