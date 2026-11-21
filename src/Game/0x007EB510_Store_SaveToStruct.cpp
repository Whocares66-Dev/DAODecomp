void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x007EB510 Store::SaveToStruct.

namespace ECBase { template<class T> class ECDynArray { public: static int s_default; }; }
namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    int pad;
    __forceinline T& operator[](unsigned int i) { if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return (T&)ECBase::ECDynArray<T>::s_default; }
    __forceinline unsigned int size() const { if (!first) return 0; return last - first; }
};
}


namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void SetInt32(unsigned int fieldId, void* value);
    void ResizeList(unsigned int count);
    void GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    void SetListElementDword(int index, int* value);
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
    int pad[4];
};
}

class CCObject {
public:
    void SaveToStruct(void* block);
};

class ItemRepository {
public:
    virtual ~ItemRepository();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SaveItemList(void* block, unsigned int fieldId);
};

class Store {
public:
    virtual ~Store();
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
    virtual void SaveToStruct(void* block);
    virtual void vf58();
    virtual int ReadFields(void* gff, void* structRef, unsigned int flags);
    int pad0[(0x444 - 4) / 4];
    SmartData::Attribute<ItemRepository*> inventory;
    SmartData::Attribute<int> markUp;
    SmartData::Attribute<int> markDown;
    int money;
    int maxBuyPrice;
    int unk47C;
    std::vector<unsigned int> willNotBuy;
    std::vector<unsigned int> willOnlyBuy;
};

// FUNCTION: 0x007EB510
void Store::SaveToStruct(void* block)
{
    Gff4::BlockRef* this_00 = (Gff4::BlockRef*)block;
    if (this_00->a != 0) {
        ((CCObject*)this)->SaveToStruct(this_00);
        int value = markDown.Get();
        this_00->SetInt32(0x3f16, &value);
        value = markUp.Get();
        this_00->SetInt32(0x3f17, &value);
        value = money;
        this_00->SetInt32(0x3f18, &value);
        value = maxBuyPrice;
        this_00->SetInt32(0x3f19, &value);

        Gff4::BlockRef local_18;
        this_00->GetStructFieldRef(&local_18, 0x3f1a);
        if (local_18.a != 0) {
            unsigned int* puVar1 = willNotBuy.first;
            unsigned int uVar2;
            if (puVar1 == 0) {
                uVar2 = 0;
            } else {
                uVar2 = (int)willNotBuy.last - (int)puVar1 >> 2;
            }
            local_18.ResizeList(uVar2);
            uVar2 = 0;
            while (uVar2 < willNotBuy.size()) {
                local_18.SetListElementDword(uVar2, (int*)&willNotBuy[uVar2]);
                ++uVar2;
            }
        }

        Gff4::BlockRef local_c;
        this_00->GetStructFieldRef(&local_c, 0x3f1b);
        if (local_c.a != 0) {
            unsigned int* puVar1 = willOnlyBuy.first;
            unsigned int uVar2;
            if (puVar1 == 0) {
                uVar2 = 0;
            } else {
                uVar2 = (int)willOnlyBuy.last - (int)puVar1 >> 2;
            }
            local_c.ResizeList(uVar2);
            uVar2 = 0;
            while (uVar2 < willOnlyBuy.size()) {
                local_c.SetListElementDword(uVar2, (int*)&willOnlyBuy[uVar2]);
                ++uVar2;
            }
        }

        ItemRepository* repo = inventory.Get();
        repo->SaveItemList(this_00, 0x3f1c);
    }
}

