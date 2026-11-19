namespace std {
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad0[9];
    unsigned char isNil;
};
struct _Tree {
    void* _Buynode();
    int unk0;
    TreeNode* head;
    int size;
    int unkC;
    int unk10;
};
template <class K, class V> struct map : public _Tree {
    map() {
        TreeNode* node = (TreeNode*)_Buynode();
        head = node;
        node->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk10 = 0;
    }
    ~map();
};
}

class ItemLocation {
public:
    ItemLocation(unsigned int ownerId);
    virtual ~ItemLocation();
    virtual void Add();
    virtual void * Remove(void*outRecord, void*item, int count);
    virtual void * RemoveByTag(void*outRecord, void*tag, int count);
    virtual void SaveItemList(void*structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void*save_struct, unsigned int field_id);
    virtual void LoadItemList(void*structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual int SameKey(void* a, void* b) = 0;
    virtual int GetItemByIndex(unsigned int slot) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void*item, void*location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position) = 0;
    virtual int RemoveItem(unsigned int itemId) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual int GetItemAt(void* location) = 0;
    virtual int FindItemLocation(void* out, unsigned int itemId) = 0;
    virtual void FindLocationFor(void* out, int arg2) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void * PositionToLocation(void*outLocation, void*positionIn);
    virtual void * LocationToPosition(void*outVector, void*locationIn);
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(void* owner, unsigned int invalidSlot);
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
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x007F5290
SlotItemLocation::SlotItemLocation(void* owner, unsigned int invalidSlot)
    : ItemLocation((unsigned int)owner)
{
    noSlot = invalidSlot;
}
