class CutscenePlayer {
public:
    void* FindActorById(int id);
};

namespace EC {
namespace Cutscene {
namespace Actor {

class ModelHandle {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void* name);
    virtual int vf0C(void* name);
    virtual int vf10(void* name);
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
    virtual ModelHandle* vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8(int handle);
};

class Actor {
public:
    char pad0[0x150];
    CutscenePlayer* player;
    void* GetModelHandle();
};

class ActionLinkToActor {
public:
    void Unlink();
private:
    char pad0[0x10];
    Actor* actor;          // +0x10
    char pad1[0x14];
    int actorId;           // +0x28
    int pad2[5];           // +0x2c (name)
    int field40;           // +0x40
};

// FUNCTION: 0x007D1150
void ActionLinkToActor::Unlink()
{
    Actor* target = (Actor*)actor->player->FindActorById(actorId);
    if (target != 0) {
        ModelHandle* self = (ModelHandle*)actor->GetModelHandle();
        ModelHandle* other = (ModelHandle*)target->GetModelHandle();
        int r = 0;
        if (other != 0 && other->vf4C() != 0) {
            if (field40 == 0) {
                r = other->vf4C()->vf68();
            } else {
                r = other->vf4C()->vf10((void*)&pad2);
            }
        }
        if (self != 0 && r != 0) {
            self->vfF8(r);
        }
    }
}

}
}
}
