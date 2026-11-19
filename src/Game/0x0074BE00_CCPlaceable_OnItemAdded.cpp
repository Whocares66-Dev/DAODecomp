class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual void * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
};

class InventoryStandIn {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
};

class CCObject {
public:
    void SetObjectInteractive(bool on);
};

// this is the ItemPossessor subobject of a CCPlaceable (at +0x440 from the object start)
// keeps its own CCPlaceable: C2259 'ItemPossessor' : cannot instantiate abstract class
class CCPlaceable : public ItemPossessor {
public:
    int pad1[(0x238 - 4) / 4];
    InventoryStandIn inventory;
    void OnItemAdded(void*item);
};

// FUNCTION: 0x0074BE00
void CCPlaceable::OnItemAdded(void*item)
{
    ItemPossessor::OnItemAdded(item);
    inventory.vf24();
    ((CCObject*)((char*)this - 0x440))->SetObjectInteractive(true);
}
