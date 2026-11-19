class ItemLocation {
public:
    virtual ~ItemLocation();
    int pad0[2];
};

class SlotItemLocation : public ItemLocation {
public:
    virtual ~SlotItemLocation();
    virtual void vf1C();
    virtual int SameKey(void* a, void* b);
    virtual int GetItemByIndex(unsigned int slot);
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position);
    virtual int RemoveItem(unsigned int itemId);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual int GetItemAt(void* location);
    virtual int FindItemLocation(void* out, unsigned int itemId);
    virtual void FindLocationFor(void* out, int arg2);
    virtual void* CreateIterator();
    virtual void * PositionToLocation(void*outRecord, void*position);
    virtual void * LocationToPosition(void*outPosition, void*record);
    char pad0[0x18];
};

// FUNCTION: 0x00797420
void * SlotItemLocation::PositionToLocation(void* outRecord, void* position)
{
    int* out = (int*)outRecord;
    int x = (unsigned int)*(float*)position;
    int y = (unsigned int)*((float*)position + 1);
    out[0] = 0;
    out[1] = 0;
    out[2] = x;
    out[3] = y;
    out[4] = -1;
    out[5] = -1;
    return outRecord;
}
