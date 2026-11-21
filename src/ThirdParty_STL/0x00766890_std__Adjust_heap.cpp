class VfxManager { public: static VfxManager* Get(); void Remove(int, int); };

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    void* clone;
    int state;
    int sortKey;
    bool isLeader;
    int addAnimation, removeAnimation, addSound, removeSound, slot, stature, vfx, vfxHandle;
    ~StageEntry();
};
}
using GameModePartyPicker::StageEntry;
StageEntry::~StageEntry() { if (vfxHandle != -1) VfxManager::Get()->Remove(vfxHandle, 1); }
namespace GameModePartyPicker { inline bool __stdcall operator<(StageEntry a, StageEntry b) { bool r = a.sortKey < b.sortKey; return r; } }
struct PartyPickerEntryLess { bool operator()(StageEntry a, StageEntry b) const { return a.sortKey < b.sortKey; } };
#include <algorithm>
// FUNCTION: 0x00766890 std::_Adjust_heap<GameModePartyPicker::StageEntry *,int,GameModePartyPicker::StageEntry>
template void std::_Adjust_heap(StageEntry*, int, int, StageEntry, PartyPickerEntryLess);







