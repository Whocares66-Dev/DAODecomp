#include <intrin.h>
// Candidate for 0x005C8670 EC::ChunkManager::Unload.

class IRoomLayout;
namespace EC { class ChunkManager; }
namespace Graphics {
class ISpeedTreeWorld {
public:
    virtual ~ISpeedTreeWorld();
    virtual void SetWind(void* wind);
};

class ISceneInstance {
public:
    virtual ~ISceneInstance();
    char pad0[0x80 - 4];
    ISpeedTreeWorld* speedTreeWorld;
    void RemoveObject(void* obj, bool flag);
    void RemoveLayoutObjects(IRoomLayout* roomLayout);
};
}

namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    virtual ~CSpeedTreeWind();
};
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Unload(EC::ChunkManager* owner, bool flag);
};

class RoomStateListener {
public:
    virtual ~RoomStateListener();
};

namespace GraphicsStructures {
class SpeedTreeLibrary {
public:
    virtual ~SpeedTreeLibrary();
};

}
namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

namespace Core {
class PointerArray {
public:
    void DeleteAll();
    IRoomLayout** items;
    unsigned int count;
};
}

namespace EC {
class ChunkManager {
public:
    char pad0[0x424];
    Core::PointerArray rooms424;
    char pad1[0x4E0 - 0x42C];
    Graphics::ISceneInstance* scene4E0;
    RoomStateListener* listener4E4;
    char pad2[0x510 - 0x4E8];
    bool flag510;
    char pad3[0x530 - 0x511];
    IRoomLayout* layoutChunk;
    GraphicsStructures::SpeedTreeLibrary* field534;
    Graphics::ISceneInstance* scene538;
    GraphicsStructures::CSpeedTreeWind* speedTreeWind;

    __forceinline IRoomLayout** roomSlot(unsigned int i)
    {
        return (i >= rooms424.count) ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : (rooms424.items + i);
    }

    void Unload();
};
}

// FUNCTION: 0x005C8670
void EC::ChunkManager::Unload()
{
    if (flag510) {
        if (speedTreeWind != 0) {
            scene4E0->speedTreeWorld->SetWind(0);
            GraphicsStructures::CSpeedTreeWind* w = speedTreeWind;
            if (w != 0) {
                delete w;
            }
            speedTreeWind = 0;
        }
        Graphics::ISceneInstance* s = scene538;
        if (s != 0) {
            scene4E0->RemoveObject(s, false);
            s = scene538;
            if (s != 0) {
                delete s;
            }
            scene538 = 0;
        }
        IRoomLayout* lc = layoutChunk;
        if (lc != 0) {
            lc->Unload(this, false);
            scene4E0->RemoveLayoutObjects(layoutChunk);
            lc = layoutChunk;
            if (lc != 0) {
                delete lc;
            }
            layoutChunk = 0;
        }
        for (unsigned int i = 0; i < rooms424.count; ++i) {
            if (*roomSlot(i) != 0) {
                // Reload the array bounds before invoking the room callback.
                _ReadWriteBarrier();
                (*roomSlot(i))->Unload(this, false);
                scene4E0->RemoveLayoutObjects(*roomSlot(i));
            }
        }
        rooms424.DeleteAll();
        if (field534 != 0) {
            delete field534;
            field534 = 0;
        }
        if (listener4E4 != 0) {
            delete listener4E4;
            listener4E4 = 0;
        }
        flag510 = false;
    }
}




