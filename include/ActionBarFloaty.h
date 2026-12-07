#pragma once
class FloatySource;
#include "Floaty.h"
#include "SmartData/Attribute.h"
class CCObject;
class FloatyData
{
  public:
    int pad0;
    SmartData::Attribute<float> value;
    bool flag;
};
#define V10(n)                                                                                                         \
    virtual void vf##n##0();                                                                                           \
    virtual void vf##n##1();                                                                                           \
    virtual void vf##n##2();                                                                                           \
    virtual void vf##n##3();                                                                                           \
    virtual void vf##n##4();                                                                                           \
    virtual void vf##n##5();                                                                                           \
    virtual void vf##n##6();                                                                                           \
    virtual void vf##n##7();                                                                                           \
    virtual void vf##n##8();                                                                                           \
    virtual void vf##n##9();
class CCCreature;
class FloatyTarget
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual CCCreature *GetCreature();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual FloatyData *GetFloatyData();
    FloatyData *GetFloatyData2()
    {
        return GetFloatyData();
    }
};
class FloatySource
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual FloatyTarget *GetTarget();
};
class ActionBarFloaty : public Floaty
{
  public:
    ActionBarFloaty();
    virtual void Init(bool announce, CCObject *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
    int pad4C;
    float lastProgress;
    bool lastProgressWasInterrupted;
};
