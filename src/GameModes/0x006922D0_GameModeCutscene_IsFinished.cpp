class GameModeCutscene {
public:
    char pad0[0xcc];
    bool unkCC;
    bool IsFinished();
};
// FUNCTION: 0x006922D0
bool GameModeCutscene::IsFinished()
{
    return unkCC;
}
