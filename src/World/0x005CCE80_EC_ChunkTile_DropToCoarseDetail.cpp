namespace EC {

class CExteriorChunk {
public:
    void AddDetailRef(int detail);
    void ReleaseDetailRef(int level);
};

class ChunkTile {
public:
    int pad0[161];                 // 0x000 .. 0x283
    void* unk284;                  // 0x284
    CExteriorChunk* unk288;        // 0x288
    int pad1[11];                  // 0x28C .. 0x2B7
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC

    void PlaceModel(void* model, void* layout, int flag);
    void DropToCoarseDetail(void* layout);
};

// FUNCTION: 0x005CCE80
void ChunkTile::DropToCoarseDetail(void* layout) {
    if (unk2BC == 0) {
        unk288->ReleaseDetailRef(0);
        unk2BC = 1;
        unk2B8 = -1;
        unk288->AddDetailRef(1);
        PlaceModel(unk284, layout, 0);
    }
}

}
