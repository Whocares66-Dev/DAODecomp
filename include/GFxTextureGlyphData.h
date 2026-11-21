#pragma once

class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4, unk8; int* unkC; };
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GFxTextureGlyphData : public GRefCountBase<GFxTextureGlyphData> {
public:
    virtual ~GFxTextureGlyphData();
    int unk10, unk14; volatile int unk18, unk1C;
    struct Data { volatile int unk0; int unk4; int unk8; __forceinline void Init() { unk0=0; unk4=0; unk8=0; } void FUN_00911600(unsigned) throw(); } data;
    volatile int unk2C;
    unsigned char unk30;
    GFxTextureGlyphData(unsigned value, unsigned char flag);
};
