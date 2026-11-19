class IRoomLayout {
public:
    char pad0[0x68];
    float unk68;
    float GetFogMaxIntensity();
};
// FUNCTION: 0x005CE310
float IRoomLayout::GetFogMaxIntensity()
{
    return unk68;
}
