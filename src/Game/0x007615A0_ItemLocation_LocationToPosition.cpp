struct Vector3 {
    float x;
    float y;
    float z;
    struct Zero {
        static Vector3 s_vector;
        static unsigned int s_guard;
    };
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual void SameKey() = 0;
    virtual unsigned int GetItemByIndex(unsigned int index) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location) = 0;
    virtual void RemoveItem(void* item) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual void* GetItemAt(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;
};

// FUNCTION: 0x007615A0
void* ItemLocation::LocationToPosition(void* outVector, void* locationIn)
{
    if ((Vector3::Zero::s_guard & 1) == 0) {
        Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
        Vector3::Zero::s_vector.x = 0;
        Vector3::Zero::s_vector.y = 0;
        Vector3::Zero::s_vector.z = 0;
    }
    Vector3* __restrict out = (Vector3*)outVector;
    out->x = Vector3::Zero::s_vector.x;
    out->y = Vector3::Zero::s_vector.y;
    out->z = Vector3::Zero::s_vector.z;
    return outVector;
}
