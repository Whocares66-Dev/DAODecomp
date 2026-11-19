namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int id, int* out);
};
}

namespace SmartData {
class Attribute {
public:
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetMaxValue(int value);
    int Get();
};
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void LoadItemList(void* structReader, unsigned int listId);
    int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    virtual ~ListItemLocation();
    virtual void LoadItemList(void* blockRef, unsigned int arg);
    int pad0[8];                     // +0x08..+0x27
    SmartData::Attribute maxItems;   // +0x28
};

// FUNCTION: 0x007CA990
void ListItemLocation::LoadItemList(void* blockRef, unsigned int arg)
{
    if (*(int*)blockRef != 0) {
        SmartData::Attribute* a = &maxItems;
        int value = a->Get();
        a->SetMaxValue(((Gff4::BlockRef*)blockRef)->GetRawDword(0x3f62, &value));
        ItemLocation::LoadItemList(blockRef, arg);
    }
}
