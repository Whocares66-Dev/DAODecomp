namespace Graphics {
class ISceneInstance {
public:
    void RemoveObject(void* obj, int flag);
};
}

namespace EC {

class CExteriorChunk {
public:
    void ReleaseDetailRef(int level);
};

class DetailModel {
public:
    virtual void vslot0(int flag);
};

class ChunkTile {
public:
    int pad0[160];                 // 0x000 .. 0x27F
    DetailModel* detail[2];        // 0x280, 0x284
    CExteriorChunk* unk288;        // 0x288
    int pad1[11];                  // 0x28C .. 0x2B7
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC

    void RemoveOtherDetailModels(void* layout);
};

// FUNCTION: 0x005CC770
void ChunkTile::RemoveOtherDetailModels(void* layout) {
    char* lay = (char*)layout;
    int level = 0;
    DetailModel** slot = detail;
    for (; level < 2; ++level) {
        if (level != unk2BC && *slot != 0) {
            Graphics::ISceneInstance* scene = *(Graphics::ISceneInstance**)(lay + 0x4e0);
            scene->RemoveObject(*slot, 0);
            if (*slot != 0) {
                (*slot)->vslot0(1);
            }
            *slot = 0;
            unk288->ReleaseDetailRef(level);
        }
        ++slot;
    }
}

}
