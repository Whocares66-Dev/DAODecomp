#include <windows.h>
#include "ILayoutPolicy.h"
#include "IAreaLayout.h"  // verified class header (tools/adopt.py)

#pragma pack(push, 1)
class CResRef {
public:
    CResRef() {}
    CResRef(const ECBase::ECString& name);
    CResRef* CopyLowered(CResRef* out, const CResRef& src);
    int pad[16];
    char last;
};

#pragma pack(pop)
class RoomStateListener {
public:
    virtual ~RoomStateListener();
};

// The shared FixedArray declaration omits its out-of-line Resize member.
class RoomArrayResize {
public:
    void FUN_007CB2F0(unsigned count);
};
#pragma comment(linker, "/alternatename:?FUN_007CB2F0@RoomArrayResize@@QAEXI@Z=?Resize@?$FixedArray@I@@QAEXI@Z")

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    char pad1[0x4E4 - 0x4A8];
    RoomStateListener* listener4E4;
    char pad2[0x530 - 0x4E8];
    IRoomLayout* layoutChunk;
    IRoomLayout* NewRoom(int index, int roomId);
    int GetRoomIdOfCell(int key);
    const ECBase::ECString& GetRoomName(int roomId);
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
        if (rooms.count > 0) {
            rooms.DeleteAll();
        }
        reinterpret_cast<RoomArrayResize*>(&rooms)->FUN_007CB2F0(count);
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
                reinterpret_cast<CResRef*>(reinterpret_cast<char*>(room) + 0x6D)->CopyLowered(&refs.lowered, roomName);
                ECBase::ECString filename = GetRoomName(roomId) + L".rml";
                refs.filename.CResRef::CResRef(filename);
                typedef void (__thiscall *LoadRml)(IRoomLayout*, const CResRef&, ChunkManager*);
                reinterpret_cast<LoadRml>((*reinterpret_cast<void***>(room))[3])(room, refs.filename, this);
                if (*reinterpret_cast<int*>(reinterpret_cast<char*>(room) + 0x264) != 3) {
                    rooms[key] = room;
                } else {
                    typedef void (__thiscall *Destroy)(IRoomLayout*, unsigned);
                    reinterpret_cast<Destroy>((*reinterpret_cast<void***>(room))[0])(room, 1);
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    } else {
        layoutChunk = 0;
    }
}
