#include <windows.h>
#include "ResRef.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

#pragma pack(push, 1)
class CResRef {
public:
    char data[0x41];
    CResRef() {}
    __forceinline CResRef(const char* name) { FromCString(name); }
    CResRef(const std::wstring& str);
    CResRef& FromCString(const char* name);
    int IsNotEqual(const CResRef& other);
    CResRef CopyLowered(const CResRef& src);
};
#pragma pack(pop)
namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    std::wstring GetStringById(unsigned int id, void* defaultValue);
};
}
class CResGFF {
public:
    int pad0[0x68/4];
    CResRef resRef;
    CResRef ReadFieldCResRef(unsigned int* structRef, const char* label, int* success, const CResRef& defaultValue);
};
extern unsigned int g_inventoryFlags;
class InventoryFlagsGuard {
public:
    unsigned int saved;
    __forceinline InventoryFlagsGuard() : saved(g_inventoryFlags) { g_inventoryFlags |= 2; }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class CCPlaceable {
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
    virtual void vf54();
    virtual void SaveToStruct(void* saveStruct);
    virtual int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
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
    virtual int LoadFromStruct(void* gffStruct);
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
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual int LoadTemplate(ResRef* resref, bool flag, void* tag);
    virtual void FinishLoad(unsigned int param);

    unsigned int LoadFromAreaInstance(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef, unsigned int param4, int param5);
};

// FUNCTION: 0x0074EFE0
unsigned int CCPlaceable::LoadFromAreaInstance(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef, unsigned int param4, int param5)
{
    int success;
    ResRef templateRef;
    unsigned int result = 0;
    if (gff) {
        reinterpret_cast<CResRef&>(templateRef).CopyLowered(gff->ReadFieldCResRef(structHandle, "TemplateResRef", &success, CResRef("")));
        if (success)
            result = LoadTemplate(&templateRef, false, (void*)param5);
        if (CResRef(gff->resRef).IsNotEqual(reinterpret_cast<const CResRef&>(templateRef)))
            result |= ReadFields(gff, structHandle, 2);
        else
            result |= 1;
    } else {
        if (!blockRef->block) goto done;
        InventoryFlagsGuard guard;
        unsigned int defaultValue = 0;
        reinterpret_cast<CResRef&>(templateRef).CopyLowered(CResRef(blockRef->GetStringById(3, &defaultValue)));
        result = LoadTemplate(&templateRef, true, (void*)param5);
        result |= LoadFromStruct(blockRef);
    }
done:
    if (result) FinishLoad(param4);
    return result;
}
