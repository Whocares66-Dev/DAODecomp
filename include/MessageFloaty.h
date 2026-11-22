#pragma once
#include <xmmintrin.h>
namespace std { class wstring; }
class Floaty {
public:
    Floaty();
    virtual ~Floaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual bool HasStyle(int style);
    virtual void Update();
    virtual void SetMessage(std::wstring* text, int style, unsigned int colour, float duration);
    virtual void SetIcon();
    virtual void OnSignalDamage();
    void QueueCreate(int symbolId);
    int unk4[3];
    union { void* unk10; void* target; };
    union { unsigned int unk14; int messageId; };
    bool unk18;
    union { float unk1C; float duration; };
    bool unk20;
    bool unk21;
    union { bool unk22; unsigned char flag22; };
    int unk24;
    int unk28[2];
    int unk30[2];
    float unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
};
class MessageFloaty : public Floaty {
public:
    MessageFloaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual bool HasStyle(int style);
    virtual void SetMessage(std::wstring* text, int style, unsigned int colour, float duration);
    union { int unk50; int style50; };
};

