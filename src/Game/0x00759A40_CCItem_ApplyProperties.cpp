extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
class CCObject;
class CCItem;
// Applies the item properties and recursively applies the properties of installed runes.

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void vf00();
    T* first;
    T* last;
    T* capacity;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0u : (unsigned)(last - first); }
    __forceinline T& ElementOrDefault(unsigned i, T* data) {
        if (i < (data == 0 ? 0u : (unsigned)(last - data))) {
            _ReadBarrier();
            return data[i];
        }
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[3];
    T value;
    __declspec(noinline) T& Get() { return value; }
};
}


class CCItem {
public:
    virtual ~CCItem();
    virtual void SetId(unsigned int id);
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
    virtual void* GetItemContainer();
    virtual void vf38();
    virtual void* AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* structBuilder);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int flag);
    virtual int ReadFields(void* gff, unsigned int* structHandle, unsigned int flags);
    virtual void GetDebugString(void* outName);
    virtual void vf64();

    void ApplyProperty(CCObject* wearer, CCObject* outer_item, int index);
    void ApplyProperties(CCObject* wearer, CCObject* outer_item);

    int pad0[(0x4BC - 4) / 4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > runeSlots;
    int pad1[(0x680 - 0x4BC - 0x1C) / 4];
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > properties;
};

// FUNCTION: 0x00759A40
void CCItem::ApplyProperties(CCObject* wearer, CCObject* outer_item)
{
    unsigned i = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> >* attr = &properties.Get();
    for (; i < attr->size(); ++i) {
        ApplyProperty(wearer, outer_item, (int)i);
    }

    unsigned long j = 0;
    for (; j < runeSlots.Get().size(); ++j) {
        ECBase::ECDynArray<unsigned int>* rs = &runeSlots.Get();
        unsigned int* first = rs->first;
        _ReadBarrier();
        unsigned int& id = rs->ElementOrDefault(j, first);
        CClientExoApp* app = g_clientExoApp;
        CCItem* item = app->GetItemById(id);
        if (item != 0)
            item->ApplyProperties(wearer, outer_item);
    }

    vf64();
}
