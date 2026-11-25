namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk00;
    int begin;
    int end;
    int capEnd;
    void InsertAt(void** value, unsigned int index);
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
};
}

class ItemSub {
public:
    virtual ~ItemSub();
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
    virtual void SetSlot(int value);
};

class CCItem {
public:
    int pad0[0x180];
    ItemSub sub;
};

class ListItemLocation {
public:
    int pad0[2];
    ECBase::ECDynArray<void*> items;   // +0x08
    SmartData::Attribute itemCount;    // +0x18
    void InsertItem(void* item, void* location);
};

// FUNCTION: 0x007CAC30
void ListItemLocation::InsertItem(void* item, void* location)
{
    int* loc = (int*)location;
    unsigned int index = (unsigned int)loc[0];
    ECBase::ECDynArray<void*>* arr = &items;
    arr->InsertAt(&item, index);
    int count = arr->begin == 0 ? 0 : (arr->end - arr->begin) >> 2;
    itemCount.SetMaxValue(count);
    CCItem* ci = (CCItem*)item;
    ci->sub.SetSlot(loc[1]);
}
