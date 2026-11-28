// Candidate for 0x006BCC30 CCCreature::LoadEquipItemList. Check: python
// tools/daocheck.py <this file>
#include <new>

class CResGFF
{
  public:
    int GetList(void *outList, unsigned int *structHandle, char *label);
    unsigned int GetListCount(void *list);
    int GetListElement(unsigned int *outStruct, void *list, unsigned int index);
    unsigned int GetStructType(unsigned int *structHandle);
    int ReadFieldINT(unsigned int *structHandle, char *label, int *success, int defaultValue);
};

class ItemLocation;
class Inventory;
class CCItem;

// The folded accessor returns the inventory pointer stored at attribute +0xC.
// Its body lets VC8 retain the original call evaluation order.
class Stub
{
  public:
    __declspec(noinline) Inventory *&GetAddress_0xC()
    {
        return *(Inventory **)((char *)this + 0xC);
    }
};

namespace SmartData
{
class Attribute
{
  public:
    int pad0[4];
    Inventory *Get();
};
} // namespace SmartData

// The consolidated ItemMove/ItemPossessor headers also declare incomplete
// CCItem/ItemLocation classes, so these stand-ins supply the methods needed
// here.
class ItemMove
{
  public:
    int pad0[0x60 / 4];
    ~ItemMove();
};

class ItemLocation
{
  public:
    ItemMove AddItemFindingPlace(CCItem *item);
    void LoadItemsFromTemplate(CResGFF *gff, unsigned int *structHandle);
};

class Inventory : public ItemLocation
{
};

class CCItem
{
  public:
    int pad0[0x700 / 4 - 1];
    CCItem(int id, int baseItem);
    virtual ~CCItem();
    int LoadFromListEntry(CResGFF *gff, unsigned int *entry);
};

class CCCreature
{
  public:
    int pad0[0xBF0 / 4];
    SmartData::Attribute inventory; // 0xBF0
    int pad1[(0xC58 - 0xC00) / 4];
    int loading; // 0xC58
    bool CanEquipItemInSlot(CCItem *item, unsigned int slot, unsigned char *reason);
    void Equip(CCItem *item, unsigned int slot, int setNumber);
    void LoadEquipItemList(CResGFF *gff, unsigned int *gffStruct, bool replaceInventory);
};

// FUNCTION: 0x006BCC30
void CCCreature::LoadEquipItemList(CResGFF *gff, unsigned int *gffStruct, bool replaceInventory)
{
    CCCreature *self = this;
    if (self->loading == 0)
    {
        char list[20];
        if (gff->GetList(list, (unsigned int *)gffStruct, "Equip_ItemList") == 1)
        {
            unsigned int count = gff->GetListCount(list);
            unsigned int i = 0;
            if (i < count)
            {
                do
                {
                    unsigned int structHandle;
                    gff->GetListElement(&structHandle, list, i);
                    CCItem *item = new CCItem(-1, 0);
                    if (item != 0)
                    {
                        if (item->LoadFromListEntry(gff, &structHandle) == 0)
                        {
                            delete item;
                        }
                        else
                        {
                            unsigned int slot = gff->GetStructType(&structHandle);
                            unsigned char reason;
                            if (CanEquipItemInSlot(item, slot, &reason))
                            {
                                int success = 0;
                                int setNumber = gff->ReadFieldINT(&structHandle, "SetNumber", &success, -1);
                                Equip(item, slot, setNumber);
                            }
                            else
                            {
                                if (reason == 0)
                                    ((Stub *)&inventory)->GetAddress_0xC()->AddItemFindingPlace(item);
                                else if (reason == 2)
                                    ((Stub *)&inventory)->GetAddress_0xC()->AddItemFindingPlace(item);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
        if (replaceInventory)
        {
            if (inventory.Get() != 0)
            {
                ((Stub *)&inventory)->GetAddress_0xC()->LoadItemsFromTemplate(gff, gffStruct);
            }
        }
    }
}
