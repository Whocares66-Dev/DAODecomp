#include <map>

class CCItem;

struct ItemLocationKey {
    unsigned int index, group, slot, set, unk10, unk14;
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    ItemLocationKey* FindItemLocation(ItemLocationKey* out, CCItem* item);
    std::map<unsigned int, CCItem*> slots;
    unsigned int unk14;
    CCItem* unk18;
    unsigned int noSlot;
};

struct SlotIter {
    std::map<unsigned int, CCItem*>::const_iterator it;
    bool valid;
};

__forceinline CCItem* const& CurrentId(const SlotIter& s, const SlotItemLocation* owner) {
    return s.valid ? s.it->second : owner->unk18;
}
__forceinline const unsigned int& CurrentSlot(const SlotIter& s, const SlotItemLocation* owner) {
    return s.valid ? s.it->first : owner->unk14;
}
// FUNCTION: 0x007F5080
ItemLocationKey* SlotItemLocation::FindItemLocation(ItemLocationKey* out, CCItem* item)
{
    SlotItemLocation* owner = this;
    SlotIter s;
    unsigned int value;
    std::map<unsigned int, CCItem*>* m = &slots;
    if (!m->empty()) {
        s.it = m->begin();
        s.valid = true;
        while (s.valid) {
            CCItem* const& id = CurrentId(s, owner);
            if (id == item) {
                const unsigned int& slot = CurrentSlot(s, owner);
                value = slot;
                out->set = ~0u;
                out->slot = value;
                out->group = 0;
                out->index = 0;
                goto found;
            }
            if (!s.valid) break;
            ++s.it;
            if (s.it == m->end()) break;
        }
    }
    value = owner->noSlot;
    out->set = ~0u;
    out->slot = value;
    out->group = 0;
    out->index = 0;
found:
    ((volatile ItemLocationKey*)out)->unk14 = ~0u;
    ((volatile ItemLocationKey*)out)->unk10 = ~0u;
    return out;
}
