namespace GraphicsStructures {
__declspec(align(16)) struct Vec3 {
    float x, y, z, w;
};

void* CreateSphereDeviceMesh(Vec3* centre, float radius, int segments);

class GraphicsStructuresManager {
public:
    int pad0[0xa8 / 4];
    void* unitSphereDeviceMesh;
    void* GetUnitSphereDeviceMesh();
};
}

// FUNCTION: 0x00573010
void* GraphicsStructures::GraphicsStructuresManager::GetUnitSphereDeviceMesh()
{
    if (unitSphereDeviceMesh == 0) {
        GraphicsStructures::Vec3 centre;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        unitSphereDeviceMesh = GraphicsStructures::CreateSphereDeviceMesh(&centre, 1.0f, 8);
    }
    return unitSphereDeviceMesh;
}
