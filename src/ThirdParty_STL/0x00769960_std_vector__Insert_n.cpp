#include <vector>
namespace GameModePartyPicker {
struct StageEntry {
    unsigned int creature;
    void* clone;
    int state, sortKey;
    bool isLeader;
    int addAnimation, removeAnimation, addSound, removeSound, slot, stature, vfx, vfxHandle;
    ~StageEntry();
    bool operator==(const StageEntry& o) const { return creature == o.creature; }
    bool operator<(const StageEntry& o) const { return creature < o.creature; }
};
}
// FUNCTION: 0x00769960 std::vector<GameModePartyPicker::StageEntry>::_Insert_n
template class std::vector<GameModePartyPicker::StageEntry>;
