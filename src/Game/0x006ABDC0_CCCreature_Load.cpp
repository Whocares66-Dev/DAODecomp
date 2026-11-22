#include <windows.h>
#include "ResRef.h"

namespace std {
class wstring {
public:
    int pad[7];
    wstring() {}
    ~wstring();
};
}

namespace Gff4 {
class BlockRef {
public:
    int unk0;
    std::wstring GetStringById(unsigned int id, void* defaultValue);
};
}

#pragma pack(push, 1)
class CResRef {
public:
    char data[65];
    CResRef() {}
    CResRef(const char* name) { FromCString((char*)name); }
    CResRef(const std::wstring& wstring);
    int IsNotEmpty() const;
    int IsNotEqualNoCase(char* name);
    CResRef CopyLowered(const CResRef& src);
    void* FromCString(char* name);
    int IsNotEqual(void* other);
};
#pragma pack(pop)

class CResGFF {
public:
    CResRef ReadFieldCResRef(unsigned int* structRef, char* label, int* success, const CResRef& defaultValue);
};

extern unsigned int g_inventoryFlags;

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual int ReadFields(CResGFF* a, unsigned int* b, unsigned int c);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual int LoadFromStruct(Gff4::BlockRef* gffStruct);
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual int LoadTemplate(void* resref, bool flag, void* tag);
    virtual void OnCreated(int gffStruct);

    int Load(CResGFF* templateReader, unsigned int* arg2, Gff4::BlockRef* saveStruct, int flag);
    char pad0[0x3d8 - 4];
    CResRef dialogResRef;              // 0x3d8
    char pad1[0x7b4 - 0x419];
    bool modelBuildAllowed;   // 0x7b4
    char pad2[0x860 - 0x7b5];
    unsigned char dialogNotEmpty;      // 0x860
    char pad3[0xc58 - 0x861];
    int loading;                       // 0xc58

    void LoadEquipmentLayout();
};

// FUNCTION: 0x006ABDC0
int CCCreature::Load(CResGFF* templateReader, unsigned int* arg2, Gff4::BlockRef* saveStruct, int flag)
{
    bool savedAllowed = modelBuildAllowed;
    modelBuildAllowed = false;
    ResRef templateRes;
    int result = 0;
    loading = saveStruct->unk0 != 0;
    int success;
    if (saveStruct->unk0 != 0)
    {
        struct Guard {
            unsigned int saved;
            __forceinline Guard() : saved(g_inventoryFlags) { g_inventoryFlags |= 2; }
            __forceinline ~Guard() { g_inventoryFlags = saved; }
        } guard;
        void* defaultString = 0;
        ((CResRef*)&templateRes)->CopyLowered(CResRef(saveStruct->GetStringById(3, &defaultString)));
        result = 1;
        if (LoadTemplate(&templateRes, true, 0) == 0 || LoadFromStruct(saveStruct) == 0)
            result = 0;
    }
    else if (templateReader != 0)
    {
        ((CResRef*)&templateRes)->CopyLowered(templateReader->ReadFieldCResRef(arg2, "TemplateResRef", &success, CResRef("")));
        if (success == 1 && ((CResRef*)&templateRes)->IsNotEqualNoCase("") != 0)
        {
            result = LoadTemplate(&templateRes, false, 0);
            if (result != 0)
            {
                if (CResRef(*(CResRef*)((char*)templateReader + 0x68)).IsNotEqual(&templateRes) != 0)
                    result = ReadFields(templateReader, arg2, 2);
            }
        }
    }
    CResRef dialog = templateReader->ReadFieldCResRef(arg2, "DialogResRef", &success, CResRef(""));
    if (success != 0)
    {
        dialogResRef.CopyLowered(dialog);
        dialogNotEmpty = dialog.IsNotEmpty() != 0;
    }
    modelBuildAllowed = savedAllowed;
    loading = 0;
    if (result != 0)
        OnCreated(flag);
    LoadEquipmentLayout();
    return result;
}
