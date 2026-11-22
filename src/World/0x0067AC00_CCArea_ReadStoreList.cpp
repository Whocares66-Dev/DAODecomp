#include "CGameObject.h"

class CResGFF {
public:
    virtual ~CResGFF();
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* volatile list);
    int GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index);
    unsigned int GetStructType(unsigned int* structHandle);
};

namespace Gff4 {
struct BlockRef {
    void* a;
    int b;
    int offset;
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
};
}

class CCArea;

class Store {
public:
    Store();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(CCArea* owner, void* field, int flag);
    unsigned int LoadFromAreaStruct(CResGFF* gff3, unsigned int* structRef, Gff4::BlockRef* blockRef);
    char pad0[0x49c];
};

struct StoreAllocation {
    void* memory;
    __forceinline StoreAllocation() : memory(::operator new(sizeof(Store))) {}
    __forceinline ~StoreAllocation() { ::operator delete(memory); }
};

__forceinline void* operator new(unsigned int, StoreAllocation& allocation) throw() {
    return allocation.memory;
}

struct StoreConstruction {
    StoreAllocation allocation;
    __forceinline StoreConstruction(Store*& store) {
        store = new (allocation) Store();
    }
};

class CResARE : public CResGFF {};
class CCArea : public CGameObject, public CResARE {
public:
    int ReadStoreList(unsigned int* tree, Gff4::BlockRef* structRef);
};

// FUNCTION: 0x0067AC00
int CCArea::ReadStoreList(unsigned int* tree, Gff4::BlockRef* structRef)
{
    struct { Gff4::BlockRef ref; Gff4::BlockRef elem; } data = {{0, 0, 0}, {0, 0, 0}};

    union { void* storage; unsigned int handle; } slot;
    Store* s0;
    struct { Gff4::BlockRef tmp; struct { unsigned int handle; char label[16]; } list; } buffers;
    if (structRef->a != 0) {

        data.ref = *((Gff4::BlockRef*)structRef)->GetStructListField(&buffers.tmp, 0x3e91);
        if (data.ref.a != 0) {
            unsigned int count = data.ref.GetListCount();
            unsigned int n;
            (volatile unsigned int&)n = count;
            unsigned int index = 0;
            if (count > 0) {
                do {
                    data.elem = *(Gff4::BlockRef*)data.ref.GetStructListElement(&buffers.tmp, index);
                    if (data.elem.a != 0) {
                        reinterpret_cast<StoreConstruction*>(&slot.storage)->StoreConstruction::StoreConstruction(s0);
                        if (s0 != 0) {
                            if (s0->LoadFromAreaStruct(0, 0, &data.elem) == 0) {
                                delete s0;
                            } else {
                                s0->SetLocation(this, (char*)s0 + 0x120, 0);
                            }
                        }
                    }
                    index++;
                } while (index < (unsigned int)n);
            }
            return 1;
        }
    }

    
    if (CResGFF::GetList(&buffers.list, tree, "StoreList") != 0) {
        unsigned int index = 0;
        {
            
            for (; index < CResGFF::GetListCount(&buffers.list); ++index) {
                if (CResGFF::GetListElement(&slot.handle, &buffers.list.handle, index) != 0 && CResGFF::GetStructType(&slot.handle) == 0xb) {
                    Store* s2 = new Store();
                    if (s2 != 0) {
                        if (s2->LoadFromAreaStruct(static_cast<CResGFF*>(this), &slot.handle, &data.elem) == 0) {
                            delete s2;
                        } else {
                            s2->SetLocation(this, (char*)s2 + 0x120, 0);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
