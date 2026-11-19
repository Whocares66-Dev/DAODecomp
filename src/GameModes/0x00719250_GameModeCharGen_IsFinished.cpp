class GameModeCharGen {
public:
    char pad0[0x86];
    bool unk86;
    bool IsFinished();
};
// FUNCTION: 0x00719250
bool GameModeCharGen::IsFinished()
{
    return unk86;
}
