struct Vec4 { float x, y, z, w; };

class CCArea {
public:
    int RoomAt(void* point);
};

class CutscenePlayer {
public:
    CCArea* area;
};

class Room {
public:
    char pad0[0x14];
    int roomId;
};

class Entity {
public:
    virtual void vs0(); virtual void vs1(); virtual void vs2(); virtual void vs3(); virtual void vs4();
    virtual void vs5(); virtual void vs6(); virtual void vs7(); virtual void vs8(); virtual void vs9();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(int room);
};

class ModelHandle {
public:
    virtual void vs0(); virtual void vs1(); virtual void vs2(); virtual void vs3(); virtual void vs4();
    virtual void vs5(); virtual void vs6(); virtual void vs7(); virtual void vs8(); virtual void vs9();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23(); virtual void vs24();
    virtual void vs25(); virtual void vs26(); virtual void vs27(); virtual void vs28(); virtual void vs29();
    virtual void vs30(); virtual void vs31(); virtual void vs32(); virtual void vs33(); virtual void vs34();
    virtual void vs35(); virtual void vs36(); virtual void vs37(int room);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void UpdateRoom();
    Entity* GetEntity();
    ModelHandle* GetModelHandle();
    void* GetPosition(void* outPosition);

    char pad0[0x20];
    int room;
    char pad1[0x150 - 0x24];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007D06C0
void EC::Cutscene::Actor::UpdateRoom()
{
    if (player->area == 0) {
        return;
    }
    Entity* entity = GetEntity();
    ModelHandle* model = GetModelHandle();
    if (entity == 0 && model == 0) {
        return;
    }
    CCArea* area = player->area;
    __declspec(align(16)) Vec4 pos;
    void* p = GetPosition(&pos);
    int r = area->RoomAt(p);
    if (entity != 0) {
        entity->vs15(r);
    } else if (model != 0) {
        model->vs37(r);
    }
    if (r != 0) {
        room = ((Room*)r)->roomId;
    }
}
