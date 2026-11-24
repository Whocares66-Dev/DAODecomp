#include "ItemMove.h"
#include "CCItem.h"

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
                        delete item;
                    } else {
                        AddItemFindingPlace(item);
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(list));
        }
    }
}
