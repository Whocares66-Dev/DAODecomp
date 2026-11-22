// Supply the template-loading declarations absent from the shared interfaces.
// The existing virtual slots and ItemMove layout remain defined by ItemMove.h.
#define ForScript_DestroyObject(arg) ForScript_DestroyObject(arg); \
    CCItem(int id, int baseItem); \
    int pad4[0x1BF]; \
    int LoadFromListEntry(void* gff, void* entry)
#define MoveItemFindingPlace(a, b) MoveItemFindingPlace(a, b); \
    virtual ~ItemLocation(); \
    unsigned int ownerId; \
    void* AddItemFindingPlace(void* out, void* item); \
    void LoadItemsFromTemplate(void* gff_struct, int template_index)
#include "ItemMove.h"
#undef MoveItemFindingPlace
#undef ForScript_DestroyObject

class CResGFF {
public:
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
};

// FUNCTION: 0x00761EC0
void ItemLocation::LoadItemsFromTemplate(void* gff_struct, int template_index)
{
    CResGFF* gff = (CResGFF*)gff_struct;
    char list[20];
    unsigned int elem;

    if (gff->GetList(list, (unsigned int*)template_index, "ItemList") == 1) {
        unsigned int index = 0;
        if (gff->GetListCount(list) > 0) {
            do {
                gff->GetListElement(&elem, list, index);
                CCItem* item = new CCItem(-1, 0);
                if (item != 0) {
                    if (!item->LoadFromListEntry(gff, &elem)) {
                        typedef void (__thiscall *DeletingDestructor)(CCItem*, unsigned int);
                        ((DeletingDestructor)(*(void***)item)[0])(item, 1);
                    } else {
                        int moveStore[0x18];
                        AddItemFindingPlace(moveStore, item);
                        ((ItemMove*)moveStore)->~ItemMove();
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(list));
        }
    }
}
