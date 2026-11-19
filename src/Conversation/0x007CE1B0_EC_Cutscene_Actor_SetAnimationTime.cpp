class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class CutscenePlayer {
public:
    char pad0[0x11b];
    unsigned char animSoundEvents;
};

class AnimModelPlayer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetAnimationTime(void* tree, void* clip, float t, int flag);
};

class AnimModelSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual AnimModelPlayer* GetPlayer();
};

class AnimBase {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
};

class CreatureComponents {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual AnimBase* GetModel();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();
    void SetAnimationTime(void* treeName, void* clipName, float clipTime);

    char pad0[0x150];
    CutscenePlayer* player;
    AnimModelSource* model;
    char pad1[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE1B0
void EC::Cutscene::Actor::SetAnimationTime(void* treeName, void* clipName, float clipTime)
{
    if (((int*)clipName)[5] != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                void* c = GetMappedCreature();
                if (c != 0) {
                    AnimBase* p = ((CreatureComponents*)((char*)c + 0x70))->GetModel();
                    p->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
                    return;
                }
            }
        } else {
            if (model != 0) {
                AnimModelPlayer* p = model->GetPlayer();
                p->SetAnimationTime(treeName, clipName, clipTime, player->animSoundEvents);
                return;
            }
            if (assembledEntity != 0) {
                assembledEntity->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
            }
        }
    }
}
