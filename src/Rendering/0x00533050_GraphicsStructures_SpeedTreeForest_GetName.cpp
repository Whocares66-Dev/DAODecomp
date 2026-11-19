namespace GraphicsStructures {
class SpeedTreeForest {
public:
    char pad0[0x4c];
    int unk4C;
    int* GetName();
};
}
// FUNCTION: 0x00533050
int* GraphicsStructures::SpeedTreeForest::GetName()
{
    return &unk4C;
}
