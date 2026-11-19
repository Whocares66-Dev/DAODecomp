class WorldMap {
public:
    char pad0[0x100];
    bool unk100;
    bool IsTravelInProgress();
};
// FUNCTION: 0x006FFB20
bool WorldMap::IsTravelInProgress()
{
    return unk100;
}
