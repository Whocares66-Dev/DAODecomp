extern void _invalid_parameter_noinfo();
// Candidate for 0x007EC0B0 Store::LoadFromStruct. Check: python tools/daocheck.py <this file>

namespace Gff4 {
class BlockRef {
public:
    void* a;
    unsigned int pad[2];
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    __forceinline unsigned int GetDword(unsigned int id, unsigned int value) { return GetRawDword(id, &value); }
    unsigned int GetListCount();
    unsigned int GetListElementDword(int n);
    void GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
};
}

namespace std {
template<class T>
class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    void push_back(const T& value);
    struct iterator { vector* owner; T* ptr; };
    iterator insert(iterator where, const T& value);
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    unsigned int capacity() const { return first == 0 ? 0 : end - first; }
    iterator finish() {
        T* where = last;
        if (first > where) _invalid_parameter_noinfo();
        iterator it = { this, where }; return it;
    }
    __forceinline T* fill(T* dest, const T& value) { *dest = value; return dest + 1; }
    __forceinline void append(const T& value) {
        if (size() < capacity()) { last = fill(last, value); }
        else insert(finish(), value);
    }
};
}

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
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
    virtual void SetValue(unsigned int v);
    unsigned int Get();
    void* GetAddress_0xC();
    int pad[3];
};
}

class ListItemLocation {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void ReadSlot6(void* block, unsigned int id);
    void SetMaxInventorySize(int maxSize);
};

class CCObject {
public:
    virtual ~CCObject();
    char pad0[0x444 - 4];
    void LoadFromStruct(void* block);
};

class Store : public CCObject {
public:
    SmartData::Attribute inventory;
    SmartData::Attribute markUp;
    SmartData::Attribute markDown;
    int money;
    int maxBuyPrice;
    std::vector<unsigned int> willNotBuy;
    std::vector<unsigned int> willOnlyBuy;
    int LoadFromStruct(void* block);
};

extern void _invalid_parameter_noinfo();

// FUNCTION: 0x007EC0B0
int Store::LoadFromStruct(void* blockp)
{
    register Gff4::BlockRef* block = (Gff4::BlockRef*)blockp;
    if (block->a != 0) {
        CCObject::LoadFromStruct(block);
        markDown.SetValue(block->GetDword(0x3f16, markDown.Get()));
        markUp.SetValue(block->GetDword(0x3f17, markUp.Get()));
        money = block->GetDword(0x3f18, money);
        maxBuyPrice = block->GetDword(0x3f19, maxBuyPrice);

        Gff4::BlockRef s1;
        block->GetStructFieldRef(&s1, 0x3f1a);
        if (s1.a != 0) {
            register unsigned int i = 0;
            unsigned int n = s1.GetListCount();
            if (n > 0) {
                do {
                    unsigned int v = s1.GetListElementDword(i);
                    willNotBuy.push_back(v);
                    i = i + 1;
                    n = s1.GetListCount();
                } while (i < n);
            }
        }

        Gff4::BlockRef s2;
        block->GetStructFieldRef(&s2, 0x3f1b);
        if (s2.a != 0) {
            unsigned int i = 0;
            unsigned int n = s2.GetListCount();
            if (n > 0) {
                do {
                    unsigned int v = s2.GetListElementDword(i);
                    willOnlyBuy.append(v);
                    i = i + 1;
                    n = s2.GetListCount();
                } while (i < n);
            }
        }

        ListItemLocation** loc = (ListItemLocation**)inventory.GetAddress_0xC();
        (*loc)->ReadSlot6(block, 0x3f1c);
        (*loc)->SetMaxInventorySize(-1);
        return 1;
    }
    return 0;
}
