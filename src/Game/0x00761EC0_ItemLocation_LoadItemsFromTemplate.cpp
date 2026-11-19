namespace std {
template<class T> struct vector {
    void* storage[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    int pad[8];
    ~wstring();
};
}

class ItemMove {
public:
    int pad[0x18];
    ~ItemMove() throw();
};

class CResGFF {
public:
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
};

class CCItem {
public:
    CCItem(int id, int baseItem);
    virtual ~CCItem();
    int pad4[0x1BF];
    int LoadFromListEntry(void* gff, void* entry);
};

void* operator_new(unsigned int size);

class ItemLocation {
public:
    virtual ~ItemLocation();
    unsigned int ownerId;

    void* AddItemFindingPlace(void* out, void* item);
    void LoadItemsFromTemplate(void* gff_struct, int template_index);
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
