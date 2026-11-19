namespace GraphicsStructures {
__declspec(align(16)) struct Vec3 {
    float x, y, z, w;
};

void* __cdecl CreateBoxDeviceMesh(Vec3* corner0, Vec3* corner1);

class GraphicsStructuresManager {
public:
    int pad0[0xac / 4];
    void* unitBoxDeviceMesh;
    void* GetUnitBoxDeviceMesh();
};
}

// FUNCTION: 0x00573060
void* GraphicsStructures::GraphicsStructuresManager::GetUnitBoxDeviceMesh()
{
    if (unitBoxDeviceMesh == 0) {
        GraphicsStructures::Vec3 lo;
        GraphicsStructures::Vec3 hi;
        lo.x = -0.5f;
        lo.y = -0.5f;
        lo.z = -0.5f;
        hi.x = 0.5f;
        hi.y = 0.5f;
        hi.z = 0.5f;
        unitBoxDeviceMesh = GraphicsStructures::CreateBoxDeviceMesh(&lo, &hi);
    }
    return unitBoxDeviceMesh;
}
