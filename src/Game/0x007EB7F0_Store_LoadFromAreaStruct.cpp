namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* heap;
        wchar_t buffer[8];
    };
    unsigned int length;
    unsigned int capacity;

    __forceinline const wchar_t* c_str() const {
        return capacity >= 8 ? heap : buffer;
    }
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {};
}

class CResRef {
public:
    void* FromCString(const char* name);
    CResRef(const std::wstring& wstring);
    CResRef() {}
    char name[0x41];
};

class CResGFF {
public:
    CResRef ReadFieldCResRef(unsigned int* structRef, const char* label, int* success, const CResRef& defaultValue);
};

namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    std::wstring GetStringById(unsigned int id, void* defaultValue);
};
}

namespace SmartData {
template<class T>
class Attribute {
public:
    T Get();
    int unk0, unk4, unk8, unkC;
};
}

class CCModule {
public:
    int SetNamedSlot(ECBase::ECString* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

class FlagGuard {
public:
    unsigned int old;
    __forceinline FlagGuard() : old(g_inventoryFlags) { g_inventoryFlags |= 2; }
    __forceinline ~FlagGuard() { g_inventoryFlags = old; }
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
    virtual int ReadFields(CResGFF* gff, unsigned int* structRef, unsigned int flags);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(const wchar_t* tag);
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual int LoadFromStruct(Gff4::BlockRef* block);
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
    virtual void vf1C0();
    virtual void vf1C4();
    virtual int LoadTemplate(const CResRef* resref, bool skipItems, int unused);
    SmartData::Attribute<int> objectId;  // +0x4
    int pad0[(0xb8 - 0x14) / 4];
    ECBase::ECString tagText;  // +0xb8
    unsigned int LoadFromAreaStruct(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef);
};

// FUNCTION: 0x007EB7F0
unsigned int Store::LoadFromAreaStruct(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef)
{
    int result = 0;

    vf68();
    if (blockRef->block != 0) {
        FlagGuard guard;
        unsigned int defaultValue = 0;
        CResRef templateRef(blockRef->GetStringById(3, &defaultValue));
        result = LoadTemplate(&templateRef, true, 0);
        if (result != 0) {
            result = LoadFromStruct(blockRef);
        }
    } else {
        CResRef defaultRef;
        defaultRef.FromCString("");
        CResRef templateRef = gff->ReadFieldCResRef(structHandle, "TemplateResRef", &result, defaultRef);
        if (result != 0) {
            result = LoadTemplate(&templateRef, false, 0);
            if (result != 0) {
                result = ReadFields(gff, structHandle, 2);
            }
        }
    }

    int id = objectId.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, id);
    vf70(tagText.c_str());
    vf64();
    return result;
}
