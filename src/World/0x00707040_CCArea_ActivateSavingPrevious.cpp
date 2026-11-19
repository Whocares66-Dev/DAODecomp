// Candidate for 0x00707040 CCArea::ActivateSavingPrevious.

class CClientExoApp {
public:
    void* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;

namespace EC {
class IAreaLayout {
public:
    virtual void vf00();
    virtual unsigned int GetRoomCount();
    virtual void vf08();
    virtual void* GetRoomAtIndex(int index);
};
class ChunkManager : public IAreaLayout {
public:
};
}

class IRoom {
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
    virtual void vf54();
    virtual void SetFlag(int a, int b);
};

struct __declspec(align(16)) SceneVec {
    float x, y, z, w;
};

class CCArea {
public:
    char pad0[0x45C];
    unsigned char sceneActive;
    char pad1[0x658 - 0x45D];
    EC::ChunkManager* chunkManager;
    char pad2[0x6E8 - 0x65C];
    void* unk6E8;

    void SetSceneActive(bool active);
    void* RoomAt(void* point);
    void SetFocusObject(void* object);
    void ActivateSavingPrevious();
};

// FUNCTION: 0x00707040
void CCArea::ActivateSavingPrevious()
{
    unk6E8 = g_clientExoApp->GetControlledCreatureArea();
    SetSceneActive(true);
    SceneVec p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    sceneActive = 1;
    void* object = RoomAt(&p);
    SetFocusObject(object);
    EC::ChunkManager* cm = chunkManager;
    if (cm != 0) {
        int index = 0;
        unsigned int count = cm->GetRoomCount();
        if ((int)count > 0) {
            do {
                IRoom* room = (IRoom*)cm->GetRoomAtIndex(index);
                if (room != 0) {
                    room->SetFlag(1, 0);
                }
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < (int)count);
        }
    }
}
