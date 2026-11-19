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

struct ItemLocationData {
    int unk0;
    void** begin;
    void** end;
    template <class T> __declspec(noalias) void VectorRemoveValue(const T& value);
};

class ListItemLocation {
public:
    int pad0[2];
    ItemLocationData ItemLocation_data;  // +0x08
    int pad1;
    SmartData::Attribute itemCount;      // +0x18
    void RemoveItem(void* item);
};

// FUNCTION: 0x007CAAA0
void ListItemLocation::RemoveItem(void* item)
{
    ItemLocationData* d = &ItemLocation_data;
    d->VectorRemoveValue<void*>(item);
    int count;
    if (d->begin == 0) count = 0;
    else count = ((int)d->end - (int)d->begin) >> 2;
    itemCount.SetMaxValue(count);
}
