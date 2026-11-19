namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    char pad0[0xd0];
    int unkD0;
    int* GetLightState();
};
}
// FUNCTION: 0x005B2470
int* GraphicsStructures::ObjectNodeTerrain::GetLightState()
{
    return &unkD0;
}
