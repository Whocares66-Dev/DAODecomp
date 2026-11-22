#pragma once
class FloatySource;
class Floaty {
public:
    Floaty() throw();
    virtual ~Floaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
    void QueueCreate(int symbolId);
    int pad4[3];
    FloatySource* unk10;
    unsigned int unk14;
    bool unk18;
    float unk1C;
    bool unk20;
    bool unk21;
    bool unk22;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
    int unk48;
};
class Stub { public: float GetFloat_0xC(); };
class FloatyData { public: int pad0; Stub value; int pad8[3]; bool flag; };
#define V10(n) virtual void vf##n##0(); virtual void vf##n##1(); virtual void vf##n##2(); virtual void vf##n##3(); virtual void vf##n##4(); virtual void vf##n##5(); virtual void vf##n##6(); virtual void vf##n##7(); virtual void vf##n##8(); virtual void vf##n##9();
class FloatyTarget {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8)
    virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual FloatyData* GetFloatyData();
    void* GetFloatyData2() { return GetFloatyData(); }
};
class FloatySource {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual FloatyTarget* GetTarget();
};
class ActionBarFloaty : public Floaty {
public:
    ActionBarFloaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    int pad4C;
    float unk50;
    bool unk54;
};
