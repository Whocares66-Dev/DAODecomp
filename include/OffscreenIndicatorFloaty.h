#pragma once
#include "Floaty.h"
class FloatyTarget;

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
    int pad4C;
    int unk50;
    int unk54;
};

// Compatibility names used by the consolidated owner source.
#define countdown1C unk1C
#define unk10 (reinterpret_cast<FloatyTarget*&>(Floaty::unk10))
