struct ItemKey {
    int pad0[2];
    unsigned int slot;
};

class Core {
public:
    int pad0[2];
    unsigned int field_0x10;
    void** MapFindValue(const unsigned int* key);
};

class SlotItemLocation {
public:
    void* GetItemAt(ItemKey* location);
private:
    int pad0[2];
    Core data;
};

// FUNCTION: 0x007F5170
void* SlotItemLocation::GetItemAt(ItemKey* location)
{
    Core* map = &data;
    unsigned int n = *(volatile unsigned int*)&map->field_0x10;
    if (location->slot < n) {
        void** p = map->MapFindValue(&location->slot);
        return *p;
    }
    return 0;
}
