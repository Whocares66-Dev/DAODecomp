class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual void SameKey();
    virtual void* GetItemByIndex(unsigned int index);
};

class Equipment {
public:
    int pad0[9];          // 0x00..0x23
    ItemLocation slots;   // +0x24
    void* GetItemByIndex(int index);
};

// FUNCTION: 0x00798150
void* Equipment::GetItemByIndex(int index)
{
    return slots.GetItemByIndex(index);
}
