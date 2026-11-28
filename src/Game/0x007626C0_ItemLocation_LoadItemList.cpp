#include <windows.h>
#include "CResRef.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "SaveLoadProxy.h"

namespace std
{
template <> bool vector<void *>::empty() const; // the exe calls it out of line (0x0086BEE0)
}

extern unsigned int g_inventoryFlags;
extern CClientExoApp *g_clientExoApp;

// the file reads its GFF fields in the by-address form (Gff4/BlockRef.h's
// settled signatures take their defaults another way)
namespace Gff4
{
class BlockRef
{
  public:
    void *a;
    int pad[2];
    void GetStructListField(void *out, unsigned int id);
    unsigned int GetListCount();
    void *GetStructListElement(void *out, unsigned int index);
    unsigned int GetRawDword(unsigned int id, const int &defaultValue);
    ECBase::ECString GetStringById(unsigned int id, const int &defaultValue);
};
} // namespace Gff4

// the template name the item was made from, kept at +0x220 of the object
static __forceinline ECBase::ECString &TemplateName(CCItem *item)
{
    return *reinterpret_cast<ECBase::ECString *>(reinterpret_cast<char *>(item) + 0x220);
}
static __forceinline int LoadTemplateName(CCItem *item, const ECBase::ECString &name)
{
    CResRef ref(name);
    return item->LoadTemplate(&ref, true, 0);
}

class InventoryFlagGuard
{
  public:
    unsigned int saved;
    InventoryFlagGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= 0x40;
    }
    ~InventoryFlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x007626C0
void ItemLocation::LoadItemList(void *structReader, unsigned int listId)
{
    if (*(int *)structReader != 0)
    {
        Gff4::BlockRef list;
        ((Gff4::BlockRef *)structReader)->GetStructListField(&list, listId);
        if (list.a != 0)
        {
            DestroyAllItems();
            InventoryFlagGuard guard;
            unsigned int count = list.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef entry;
                list.GetStructListElement(&entry, i);
                if (entry.a != 0)
                {
                    unsigned int itemId = entry.GetRawDword(0x17, -1);
                    CCItem *item = g_clientExoApp->GetItemById(itemId);
                    if (item == 0)
                    {
                        ECBase::ECString name = entry.GetStringById(3, 0);
                        if (name.size() > 0)
                        {
                            item = new CCItem(itemId, 0);
                            if (item == 0)
                            {
                                return;
                            }
                            if (LoadTemplateName(item, name) != 0)
                            {
                                TemplateName(item) = name;
                            }
                            else
                            {
                                delete item;
                                item = 0;
                                if (g_clientExoApp->GetGameMode() == 0xb)
                                {
                                    g_clientExoApp->saveLoadProxy->SetFlag_0x170(true);
                                }
                            }
                        }
                    }
                    if (item != 0)
                    {
                        item->LoadFromStruct(&entry);
                        __declspec(align(16)) struct
                        {
                            float x, y, z, w;
                        } p;
                        p.x = item->position.x;
                        p.y = item->position.y;
                        p.z = item->position.z;
                        ItemLocationKey key = PositionToLocation(&p);
                        ItemMove move = Add(item, key);
                        if (!reinterpret_cast<std::vector<void *> &>(move.displaced).empty())
                        {
                            move.DestroyDisplacedItems();
                        }
                    }
                }
            }
        }
    }
}
