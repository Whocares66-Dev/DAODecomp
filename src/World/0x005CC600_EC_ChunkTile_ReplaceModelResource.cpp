namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14(void* model, void* record, int maxInt, unsigned int poolId);
    static GraphicsStructuresManager* __cdecl Get();
};
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Stub {
int __cdecl ReturnMaxInt();
}

namespace EC {

class ChunkTile {
public:
    static void __cdecl ReplaceModelResource(void* model, void* detailRecord);
};

// FUNCTION: 0x005CC600
void __cdecl ChunkTile::ReplaceModelResource(void* model, void* detailRecord) {
    char* rec = (char*)detailRecord;
    if (*(int*)(rec + 0xc4) != 0) {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        void** slot = (void**)(*(char**)mgr + 0x38);
        ((void (__thiscall*)(void*, void*, void*, int, unsigned int))(*slot))(mgr, model, rec + 0xb0, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
    }
}

}
