#pragma once
class FloatyTarget;
class Floaty {
public:
    Floaty();
    virtual ~Floaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage(void* creature);
    void QueueCreate(int symbolId);
    void Show();
    void Hide();
    char pad04[0xC];
    FloatyTarget* unk10;
    unsigned int unk14;
    bool unk18;
    union { float unk1C; float countdown1C; };
    bool unk20;
    bool unk21;
    bool unk22;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
    int unk48;
    int pad4C;
};
class Stub { public: char GetByte_0xC(); };
class CCObject;
class FloatyTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* vf10();
};
class CCObject {
public:
    char pad0[0x4f8];
    Stub stub4F8;
    void GetOffscreenIndicatorPosition(int* outX, int* outY);
};
class OffscreenIndicatorFloaty : public Floaty {
public:
    OffscreenIndicatorFloaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    virtual void OnSignalDamage(void* creature);
    int unk50;
    int unk54;
};
