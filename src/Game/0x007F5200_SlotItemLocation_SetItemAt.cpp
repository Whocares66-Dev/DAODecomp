namespace std {
struct MapIter {
    void* node;
    int unk4;
};
template <class K, class V> struct map {
    V& operator[](const K& key);
    MapIter* find(MapIter* out, const K& key);
    void* head;
    unsigned int size;
    int pad0[3];
};
}

void __cdecl _invalid_parameter_noinfo();

class ItemLocation {
public:
    virtual ~ItemLocation();
    unsigned int ownerId;
};

struct SlotPosition {
    int pad0[2];
    unsigned int slot;
};

class SlotItemLocation : public ItemLocation {
public:
    virtual void SetItemAt(unsigned int itemId, void* position);
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x007F5200
void SlotItemLocation::SetItemAt(unsigned int itemId, void* position)
{
    std::map<unsigned int, void*>* m = &slots;
    unsigned int size = m->size;
    std::MapIter out;
    const unsigned int& key = ((SlotPosition*)position)->slot;
    std::MapIter* it = m->find(&out, key);
    if (it->node == 0 || it->node != m) {
        _invalid_parameter_noinfo();
    }
    if (it->unk4 != (int)size) {
        (*m)[key] = (void*)itemId;
    }
}
