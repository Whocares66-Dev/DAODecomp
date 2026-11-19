class CRoom;

class AnimBase {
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
    virtual void ForwardModel37(CRoom* room);
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    int pad1[(0x41C - 0x158) / 4];
    CRoom* room;
    void SetModelRoom();
};

// FUNCTION: 0x006951A0
void CCObject::SetModelRoom()
{
    if (animBase != 0) {
        animBase->ForwardModel37(room);
    }
}
