class CRoom {
public:
    char pad0[0x364];
    float unk364;
    float GetDarknessLevel();
};
// FUNCTION: 0x005D33E0
float CRoom::GetDarknessLevel()
{
    return unk364;
}
