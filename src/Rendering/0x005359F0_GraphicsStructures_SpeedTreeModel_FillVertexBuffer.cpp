namespace GraphicsStructures {

struct KindGeometry {
    int head[0x28 / 4];
    int sdkGeometry[(0x1c0 - 0x28) / 4];
};

class SpeedTreeModel {
public:
    int pad0[0x1ec / 4];
    KindGeometry branchGeometry;     // +0x1EC
    KindGeometry frondGeometry;      // +0x3AC
    int pad2[(0x658 - 0x56c) / 4];
    int field658;                    // +0x658
    int pad1[(0x818 - 0x65c) / 4];
    int field818;                    // +0x818

    __declspec(noinline) void WriteVertices(void* dest, void* geometry, void* layout) { *(volatile int*)dest = 0; }
    void FillLeafCardVertices(void* dest, unsigned int value);
    void FillLeafMeshVertices(void* dest, unsigned int value);
    void FillVertexBuffer(void* dest, int kind);
};

// FUNCTION: 0x005359F0
void SpeedTreeModel::FillVertexBuffer(void* dest, int kind)
{
    switch (kind) {
    case 1:
        WriteVertices(dest, (void*)branchGeometry.sdkGeometry, (void*)&branchGeometry);
        break;
    case 2:
        WriteVertices(dest, (char*)frondGeometry.sdkGeometry + 0x60, &frondGeometry);
        return;
    case 4:
        FillLeafCardVertices(dest, field658);
        return;
    case 8:
        FillLeafMeshVertices(dest, field818);
        return;
    }
    return;
}

}
