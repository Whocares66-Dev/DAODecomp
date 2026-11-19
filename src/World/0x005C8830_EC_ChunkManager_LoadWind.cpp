// Candidate for 0x005C8830 EC::ChunkManager::LoadWind.

namespace Graphics {
class ISpeedTreeWorld {
public:
    virtual ~ISpeedTreeWorld();
    virtual void SetWind(void* wind);
};

class ISceneInstance {
public:
    char pad0[0x80];
    ISpeedTreeWorld* speedTreeWorld;
    void EnableSpeedTreeWorld(bool enable);
};
}

namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    virtual ~CSpeedTreeWind();
    static void* Create(void* arg);
    bool LoadWnd(void* name);
};
}

class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();
    char pad0[0x2C - 0x4];
    int field2C[5];
    int field40;
};

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    char pad1[0x4E0 - 0x44];
    Graphics::ISceneInstance* scene4E0;
    char pad2[0x53C - 0x4E4];
    GraphicsStructures::CSpeedTreeWind* speedTreeWind;
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
    void LoadWind();
};
}

// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (field40 != 0) {
        scene4E0->EnableSpeedTreeWorld(true);
        Graphics::ISpeedTreeWorld* world = scene4E0->speedTreeWorld;
        if (speedTreeWind != 0) {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind* w =
            (GraphicsStructures::CSpeedTreeWind*)GraphicsStructures::CSpeedTreeWind::Create((void*)5);
        bool ok = w->LoadWnd((void*)&field2C);
        if (ok) {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene4E0->EnableSpeedTreeWorld(false);
        if (w != 0) {
            delete w;
        }
        return;
    }
    scene4E0->EnableSpeedTreeWorld(false);
}
