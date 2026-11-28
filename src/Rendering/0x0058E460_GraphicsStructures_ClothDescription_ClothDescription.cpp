#include <windows.h>

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class T> struct vector
{
    int pad[4];
    vector(unsigned int n = 0);
    void _Tidy();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace GraphicsStructures
{

class ClothAttachment;

class ClothSub
{
  public:
    virtual ~ClothSub()
    {
    }
};

class ClothDescription
{
  public:
    ClothDescription();
    float unk00;
    float unk04;
    float unk08;
    int gap0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    volatile int unk4c;
    float unk50;
    float unk54;
    float unk58;
    int gap5c;
    float unk60;
    float unk64;
    volatile int unk68;
    volatile int unk6c;
    volatile int unk70;
    volatile int unk74;
    volatile unsigned char unk78;
    volatile int unk7c;
    volatile float unk80;
    float unk84;
    float unk88;
    int gap8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    float unkB0;
    float unkB4;
    int gapB8[2];
    float unkC0;
    float unkC4;
    float unkC8;
    int gapCC;
    float unkD0;
    volatile unsigned char unkD4;
    volatile unsigned char unkD5;
    volatile unsigned char unkD6;
    std::vector<ClothAttachment> attachments;
    ClothSub *unkE8;
    std::wstring unkEC;
    ~ClothDescription();
};

} // namespace GraphicsStructures

// FUNCTION: 0x0058E460
GraphicsStructures::ClothDescription::ClothDescription()
    : attachments((unk00 = 0.0f, unk04 = 0.0f, unk08 = 0.0f, unk10 = 0.0f, unk14 = 0.0f, unk18 = 0.0f, unk1c = 1.0f,
                   unk20 = 0.01f, unk4c = 5, unk24 = 1.0f, unk28 = 1.0f, unk2c = 1.0f, unk30 = 0.5f, unk34 = 0.5f,
                   unk38 = 1.0f, unk3c = 1.5f, unk40 = 0.2f, unk44 = 0.2f, unk48 = 1.5f, unk50 = 0.0f, unk54 = 0.0f,
                   unk58 = 0.0f, unk68 = 2, unk6c = 0, unk60 = 0.3999999761581421f, unk70 = 0, unk74 = 0, unk64 = -1.0f,
                   unk78 = 1, unk7c = 0, unk80 = 1.0f, unk84 = 0.0f, unk88 = 0.0f, unk90 = 0.0f, unk94 = 0.0f,
                   unk98 = 0.0f, unk9c = 0.0f, unkA0 = 0.0f, unkA4 = 0.0f, unkA8 = 0.0f, unkAC = 0.0f, unkB0 = 0.0f,
                   unkB4 = 0.0f, unkC0 = 0.0f, unkC4 = 0.0f, unkC8 = 0.0f, unkD4 = 1, unkD5 = 1, unkD0 = 10000.0f,
                   unkD6 = 1, 0)),
      unkE8(0)
{
}
