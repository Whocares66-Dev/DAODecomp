#include "Math/Vector4f.h"
using Math::Vector4f;

class AttributeFloat {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(float v);
    int pad[3];
};

class AnimBase {
public:
    bool SetPosition(void* position);
};

class CCArea {
public:
    int ResortObjectByX(void* object);
};

class CCObject {
public:
    int pad0[0x22];
    AttributeFloat worldPositionX;  // +0x88
    AttributeFloat worldPositionY;  // +0x98
    int pad1[0x1E];
    Vector4f position;              // +0x120
    int pad2[0x9];
    AnimBase* animBase;             // +0x154

    void MoveLinkedObjects();
    CCArea* Area();
    void OnPositionChanged(int a1, int a2);
};

// FUNCTION: 0x00697AE0
void CCObject::OnPositionChanged(int a1, int a2)
{
    MoveLinkedObjects();
    if (animBase != 0) {
        animBase->SetPosition(&position);
    }
    CCArea* area = Area();
    if (area != 0) {
        area->ResortObjectByX(this);
    }
    worldPositionX.SetValue(position.x);
    worldPositionY.SetValue(position.y);
}
