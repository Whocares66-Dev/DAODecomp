// Candidate for 0x00753800 CCItem::LoadFromListEntry. Check: python tools/daocheck.py <this file>

#include "ResRef.h"  // verified class header (tools/adopt.py)
class CResGFF;

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
};
}


class CResRef {
public:
    void* FromCString(char* name);
    unsigned char GetLength() const;
    void* CopyLowered(void* out, void* src);
    char name[0x20];
};

class CResGFF {
public:
    CResRef* ReadFieldCResRef(CResRef* result, void* structRef, char* label, int* success, void* defaultValue);
};

namespace SmartData { class Attribute {
public:
    int Get();
};

};
class CCModule {
public:
    void SetNamedSlot(void* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CCItem {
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
    virtual int LoadTemplate(void* resref, bool flag, void* tagInfo);
    virtual void LoadModel();
    virtual void ReleaseAnimation();
    virtual void SetStackSize(int size);
    virtual int ReadEntryFields(CResGFF* gff, unsigned int* structHandle);
    int LoadFromListEntry(CResGFF* gff, unsigned int* entry);
};

// FUNCTION: 0x00753800
int CCItem::LoadFromListEntry(CResGFF* gff, unsigned int* entry)
{
    int success = 0;
    struct Buffers { char pad; char tmp[0x41]; char out[0x41]; char res2[0x41]; char res1[0x43]; } buffers;
    char *tmp = buffers.tmp, *out = buffers.out, *res2 = buffers.res2, *res1 = buffers.res1;
    ((CResRef*)tmp)->FromCString("");
    gff->ReadFieldCResRef((CResRef*)res1, entry, "TemplateResRef", &success, tmp);
    if (success == 0) {
        ((CResRef*)tmp)->FromCString("");
        void* src = gff->ReadFieldCResRef((CResRef*)res2, entry, "InventoryRes", &success, tmp);
        ((CResRef*)res1)->CopyLowered(out, src);
        if (success == 0) goto fields;
    }
    if (((CResRef*)res1)->GetLength() > 0) {
        int ok = LoadTemplate(res1, false, 0);
        success = ok;
        if (!ok) return false;
        std::wstring text(((ResRef*)res1)->ToCString());
        *(std::wstring*)((char*)this + 0x1cc) = text;
    }
fields:
    ReadEntryFields(gff, entry);
    int b = ((SmartData::Attribute*)((char*)this + 4))->Get();
    g_clientExoApp->GetModule()->SetNamedSlot((char*)this + 0xb8, b);
    vf64();
    return true;
}
