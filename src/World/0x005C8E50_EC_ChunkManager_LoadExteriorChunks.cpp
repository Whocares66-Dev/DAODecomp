// Candidate for 0x005C8E50 EC::ChunkManager::LoadExteriorChunks.

class IRoomLayout;

template<class T> class FixedArray {
public:
    void* data;
    unsigned int count;
    void Resize(unsigned int n);
};

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

class RoomStateListener {
public:
    virtual ~RoomStateListener();
};

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    void BuildVisibilityMasks(int* p);
    char pad0[0x264 - 4];
    int loadState;
};

namespace EC {
class CExteriorChunk : public IRoomLayout {
public:
    virtual ~CExteriorChunk();
    bool LoadTiles(void* layout);
};
}

class IAreaLayout {
public:
    virtual ~IAreaLayout();
    virtual unsigned int GetRoomCount();
    virtual void* RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
    virtual bool Load(void* name, int arg2);
    virtual void Clear();
    char pad0[0xA0 - 0x4];
    int unkA0;
    int unkA4;
    char pad1[0x424 - 0xA8];
    FixedArray<unsigned int> roomArray;
    char pad2[0x430 - 0x42C];
};

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
    EC::CExteriorChunk* NewExteriorChunk(int id, int cellIndex, void* name);
    void* GetRoomName(int roomId);
    int GetRoomIdOfCell(int key);
    void LoadExteriorChunks();
    char pad3[0x4E4 - 0x430];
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
    int iVar2 = unkA4;
    int iStack_4 = unkA0;
    if (iVar2 > 0 && iStack_4 > 0) {
        FixedArray<unsigned int>* rooms = &roomArray;
        rooms->Resize(iStack_4 * iVar2);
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
                                IRoomLayout** slot = key >= rooms->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : &((IRoomLayout**)rooms->data)[key];
                                *slot = ch;
                            } else {
                                delete ch;
                                IRoomLayout** slot = key >= rooms->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : &((IRoomLayout**)rooms->data)[key];
                                *slot = 0;
                            }
                        }
                }
            }
        }
    }
}
