#include <windows.h>
#include "ILayoutPolicy.h"

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* rhs) const;
    char pad[28];
};
}

namespace Core {
class PointerArray {
public:
    void DeleteAll();
};
}

namespace EC { class ChunkManager; }
class IRoomLayout;

template<class T> class FixedArray {
public:
    void Resize(unsigned int count);
    T* data;
    unsigned int count;
};

#pragma pack(push, 1)
class CResRef {
public:
    CResRef() {}
    CResRef(const std::wstring& name);
    CResRef* CopyLowered(CResRef* out, const CResRef& src);
    int pad[16];
    char last;
};

#pragma pack(pop)
class RoomStateListener {
public:
    virtual ~RoomStateListener();
};

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual void vf04();
    virtual void vf08();
    virtual void LoadRml(const CResRef& name, EC::ChunkManager* owner);
    char pad0[0x6D - 4];
    CResRef field6D;
    char pad1[0x264 - 0x6D - sizeof(CResRef)];
    int loadState;
};

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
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
};

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    char pad0[0x424 - 0x4];
    FixedArray<unsigned int> rooms424;
    char pad1[0x4E4 - 0x42C];
    RoomStateListener* listener4E4;
    char pad2[0x530 - 0x4E8];
    IRoomLayout* layoutChunk;
    IRoomLayout* NewRoom(int index, int roomId);
    int GetRoomIdOfCell(int key);
    const std::wstring& GetRoomName(int roomId);
    void BuildRoomMasks();
    void LoadInteriorRooms();
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
};
}

// FUNCTION: 0x005C8F90
void EC::ChunkManager::LoadInteriorRooms()
{
    if (listener4E4 != 0) {
        delete listener4E4;
    }
    listener4E4 = (RoomStateListener*)ILayoutPolicy::Create(4, 20.0, 120.0);
    unsigned int count = this->GetRoomCount();
    if (count > 0) {
        if (rooms424.count > 0) {
            ((Core::PointerArray*)&rooms424)->DeleteAll();
        }
        rooms424.Resize(count);
        for (unsigned int key = 0; key < count; ++key) {
            int roomId = GetRoomIdOfCell(key);
            IRoomLayout* room = NewRoom(key, roomId);
            if (room != 0) {

                struct {
                    short pad;
                    CResRef filename;
                    CResRef lowered;
                } refs;

                CResRef roomName(GetRoomName(roomId));
                room->field6D.CopyLowered(&refs.lowered, roomName);
                std::wstring filename = GetRoomName(roomId) + L".rml";
                refs.filename.CResRef::CResRef(filename);
                room->LoadRml(refs.filename, this);
                if (room->loadState != 3) {
                    FixedArray<unsigned int>* rooms = &rooms424;
                    IRoomLayout** slot = key >= rooms->count
                        ? &ECBase::ECStaticArray<IRoomLayout*>::s_default
                        : ((IRoomLayout**)rooms->data) + key;
                    *slot = room;
                } else {
                    delete room;
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    } else {
        layoutChunk = 0;
    }
}
