class IRoomLayout {
public:
    char pad0[0x64];
    float unk64;
    float GetFogMinDistance();
};
// FUNCTION: 0x005CE300
float IRoomLayout::GetFogMinDistance()
{
    return unk64;
}
