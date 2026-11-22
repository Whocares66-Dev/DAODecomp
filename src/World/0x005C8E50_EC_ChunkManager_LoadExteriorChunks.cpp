// Candidate for 0x005C8E50 EC::ChunkManager::LoadExteriorChunks.

// Supply the two out-of-line member declarations missing from the shared header.
#define GetItems() GetItems(); void Resize(unsigned count)
#define vf00() vf00(); void BuildVisibilityMasks(IAreaLayout* layout)
#include "IAreaLayout.h"
#undef vf00
#undef GetItems

class RoomStateListener {
public:
    virtual ~RoomStateListener();
};

namespace EC {
class CExteriorChunk : public IRoomLayout {
public:
    bool LoadTiles(void* layout);
    char pad0[0x264 - sizeof(IRoomLayout)];
    int loadState;
};
}

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
    EC::CExteriorChunk* NewExteriorChunk(int id, int cellIndex, void* name);
    void* GetRoomName(int roomId);
    int GetRoomIdOfCell(int key);
    void LoadExteriorChunks();
    // MSVC places derived members directly after the last base field.
    char pad3[0x4E4 - (offsetof(IAreaLayout, p4a4) + sizeof(int))];
    RoomStateListener* listener4E4;
};
}


// FUNCTION: 0x005C8E50
void EC::ChunkManager::LoadExteriorChunks()
{
    if (listener4E4) {
        delete listener4E4;
    }
    listener4E4 = 0;
    int iVar2 = ia4;
    int iStack_4 = ia0;
    if (iVar2 > 0 && iStack_4 > 0) {
        FixedArray<unsigned int>* roomSlots = &this->rooms;
        roomSlots->Resize(iStack_4 * iVar2);
        if (iStack_4 > 0) {
            for (int y = 0; y < iStack_4; ++y) {
                for (int iStack_c = 0; iStack_c < iVar2; ++iStack_c) {
                        unsigned int key = y * iVar2 + iStack_c;
                        int roomId = GetRoomIdOfCell(key);
                        if (roomId >= 0) {
                            void* name = GetRoomName(roomId);
                            EC::CExteriorChunk* ch = NewExteriorChunk(roomId, key, name);
                            if (ch == 0) break;
                            ch->BuildVisibilityMasks(0);
                            ch->LoadTiles(this);
                            if (ch->loadState != 3) {
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : &roomSlots->items[key];
                                *slot = ch;
                            } else {
                                typedef void (__thiscall *DeletingDestructor)(IRoomLayout*, unsigned);
                                (*reinterpret_cast<DeletingDestructor**>(ch))[0](ch, 1);
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : &roomSlots->items[key];
                                *slot = 0;
                            }
                        }
                }
            }
        }
    }
}
