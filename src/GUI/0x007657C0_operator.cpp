namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    void* clone;
    int state;
    int sortKey;
    bool isLeader;
    int addAnimation;
    int removeAnimation;
    int addSound;
    int removeSound;
    int slot;
    int stature;
    int vfx;
    int vfxHandle;

    ~StageEntry();
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x007657C0
bool __stdcall operator<(StageEntry a, StageEntry b)
{
    bool r = a.sortKey < b.sortKey;
    return r;
}
