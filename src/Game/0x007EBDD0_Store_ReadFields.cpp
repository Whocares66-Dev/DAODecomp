extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    void push_back(const T& value);
    void* insert(void* result, vector* container, T* where, const T& value);
    __forceinline void append(T val, T& value, unsigned int& where, unsigned int* tmp) {
        T* p = first;
        value = val;
        unsigned int size = p == 0 ? 0 : (unsigned int)(last - p);
        _WriteBarrier();
        unsigned int capacity = p == 0 ? 0 : (unsigned int)(end - p);
        if (size < capacity) {
            T* q = last;
            *q = (volatile T&)value;
            last = q + 1;
        } else {
            where = (unsigned int)last;
            if (first > (T*)where) _invalid_parameter_noinfo();
            insert(tmp, this, (T*)where, value);
        }
    }
};
}

class CResGFF;
namespace SmartData {
template<class T> class Attribute {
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
    virtual void SetValue(T value);
    T Get();
    __declspec(noinline) T* GetAddress_0xC() { return &value; }
    int pad4[2];
    T value;
};
}

class ItemLocation {
public:
    void LoadItemsFromTemplate(CResGFF* gff, unsigned int* structHandle);
};

class ListItemLocation : public ItemLocation {
public:
    void SetMaxInventorySize(int maxSize);
};

class ItemRepository : public ListItemLocation {};

class CResGFF {
public:
    int GetList(void* outList, unsigned int* structHandle, const char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    int ReadFieldINT(unsigned int* structHandle, const char* label, int* success, int defaultValue);
};

class CCObject {
public:
    virtual ~CCObject();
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
    virtual void vf54();
    virtual void vf58();
    virtual int ReadFields(CResGFF* gff, unsigned int* structRef, unsigned int flags);
    int pad0[(0x444 - 4) / 4];
};

class Store : public CCObject {
public:
    virtual int ReadFields(CResGFF* gff, unsigned int* structRef, unsigned int flags);
    SmartData::Attribute<ItemRepository*> inventory;
    SmartData::Attribute<int> markUp;
    SmartData::Attribute<int> markDown;
    int money;
    int maxBuyPrice;
    std::vector<unsigned int> willNotBuy;
    std::vector<unsigned int> willOnlyBuy;
};

// FUNCTION: 0x007EBDD0
int Store::ReadFields(CResGFF* gff, unsigned int* structRef, unsigned int flags)
{
    struct {
        unsigned char willNotBuy[0x14];
        unsigned char willOnlyBuy[0x14];
        unsigned char storeList[0x14];
    } lists;
    struct {
        union { unsigned int rejectedType; unsigned int onlyBuyIndex; };
        int success;
        union { unsigned int rejectedStruct; unsigned int acceptedType; };
        union { unsigned int insertPosition; unsigned int itemStruct; };
        unsigned int acceptedStruct;
        unsigned int insertResult[2];
    } locals;

    CCObject::ReadFields(gff, structRef, flags);
    locals.success = 0;
    int v = gff->ReadFieldINT(structRef, "MarkDown", &locals.success, markDown.Get());
    markDown.SetValue(v);
    v = gff->ReadFieldINT(structRef, "MarkUp", &locals.success, markUp.Get());
    markUp.SetValue(v);
    v = money;
    money = gff->ReadFieldINT(structRef, "StoreGold", &locals.success, v);
    v = maxBuyPrice;
    maxBuyPrice = gff->ReadFieldINT(structRef, "MaxBuyPrice", &locals.success, v);
    if (gff->GetList(lists.willNotBuy, structRef, "WillNotBuy") == 1) {
        unsigned int i = 0;
        if (gff->GetListCount(lists.willNotBuy) > i) {
            do {
                gff->GetListElement(&locals.rejectedStruct, lists.willNotBuy, i);
                locals.rejectedType = gff->ReadFieldINT(&locals.rejectedStruct, "BaseItem", &locals.success, 0);
                willNotBuy.push_back(locals.rejectedType);
                ++i;
            } while (i < gff->GetListCount(lists.willNotBuy));
        }
    }
    if (gff->GetList(lists.willOnlyBuy, structRef, "WillOnlyBuy") == 1) {
        locals.onlyBuyIndex = 0;
        if (gff->GetListCount(lists.willOnlyBuy) > 0) {
            do {
                gff->GetListElement(&locals.acceptedStruct, lists.willOnlyBuy, (volatile unsigned int&)locals.onlyBuyIndex);
                int result = gff->ReadFieldINT(&locals.acceptedStruct, "BaseItem", &locals.success, 0);
                willOnlyBuy.append(result, locals.acceptedType, locals.insertPosition, locals.insertResult);
                ++locals.onlyBuyIndex;
            } while (locals.onlyBuyIndex < gff->GetListCount(lists.willOnlyBuy));
        }
    }
    if ((flags & 9) != 9) {
        if (gff->GetList(lists.storeList, structRef, "StoreList") == 1) {
            unsigned int i = 0;
            if (gff->GetListCount(lists.storeList) > i) {
                ItemRepository** repository = inventory.GetAddress_0xC();
                do {
                    gff->GetListElement(&locals.itemStruct, lists.storeList, i);
                    (*repository)->LoadItemsFromTemplate(gff, &locals.itemStruct);
                    ++i;
                } while (i < gff->GetListCount(lists.storeList));
            }
        }
        (*inventory.GetAddress_0xC())->SetMaxInventorySize(-1);
    }
    return 1;
}
