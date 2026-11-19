class GameModePartyPicker {
public:
    char pad0[0x98];
    bool unk98;
    bool IsFinished();
};
// FUNCTION: 0x0076AAB0
bool GameModePartyPicker::IsFinished()
{
    return unk98;
}
