class GameModeLoading {
public:
    char pad0[0x14b];
    bool unk14B;
    bool ShouldUpdateLod();
};
// FUNCTION: 0x006C58E0
bool GameModeLoading::ShouldUpdateLod()
{
    return unk14B;
}
