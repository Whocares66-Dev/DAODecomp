class GameModeLoading
{
  public:
    char pad0[0x148];
    bool unk148;
    bool IsInterruptible();
};
// FUNCTION: 0x006C58C0
bool GameModeLoading::IsInterruptible()
{
    return unk148;
}
