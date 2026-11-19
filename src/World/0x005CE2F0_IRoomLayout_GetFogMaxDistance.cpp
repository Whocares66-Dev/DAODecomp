class IRoomLayout {
public:
    char pad0[0x60];
    float unk60;
    float GetFogMaxDistance();
};
// FUNCTION: 0x005CE2F0
float IRoomLayout::GetFogMaxDistance()
{
    return unk60;
}
