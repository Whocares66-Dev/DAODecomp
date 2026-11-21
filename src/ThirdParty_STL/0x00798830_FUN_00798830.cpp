// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4, zero differing bytes across all 398 bytes; only helper name conflict at +0x163. Real map member with two following ints restored cold-block copy_backward register use and both branch displacements (score 6 to 4). Tested instantiation scope, copy and assignment shapes, ItemLocation inheritance, destructor exception specs and visibility; none resolved naming. NAME: 0x00797FC0 std::_Destroy_range<EquipmentSet*> cannot be right because real VC8 headers emit byte-identical std::vector<EquipmentSet>::_Destroy there, including ret 8; free allocator _Destroy_range has three cdecl arguments. Checker rejects this folded helper alias. No fabricated declarations used.
#include <vector>
#include <map>
class SlotItemLocation {
public:
    SlotItemLocation();
    SlotItemLocation(const SlotItemLocation&);
    virtual ~SlotItemLocation();
    
    unsigned int ownerId; std::map<unsigned int, void*> slots; int unk14, unk18; unsigned int noSlot;
};
class EquipmentSet : public SlotItemLocation {
public:
    virtual ~EquipmentSet();
};
// Inserts copies of an equipment set into a vector.
// FUNCTION: 0x00798830 std::vector<EquipmentSet>::_Insert_n
template class std::vector<EquipmentSet>;
