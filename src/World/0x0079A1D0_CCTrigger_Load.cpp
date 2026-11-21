// Candidate for 0x0079A1D0 CCTrigger::Load.

namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned int size;
    unsigned int capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; }
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const wchar_t* s) : std::wstring(s) {}
    static void Format(void* dest, unsigned short* format, ...);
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

class CResRef {
public:
    char pad[0x41];
    CResRef(const std::wstring&);
    __forceinline CResRef(char* s) { FromCString(s); }
    int IsNotEmpty() const;
    CResRef CopyLowered(const CResRef& src);
    void* FromCString(char* name);
    void* FromWString(void* wstring);
};

class ResRef : public CResRef {
public:
    ResRef();
    ResRef(const std::wstring& s) : CResRef(s) {}
    ResRef(char* s) : CResRef(s) {}
};

class CResGFF {
public:
    ResRef ReadFieldCResRef(void* structRef, char* label, int* success, const CResRef& defaultValue);
};

namespace Gff4 {
class BlockRef {
public:
    std::wstring GetStringById(unsigned int id, const std::wstring& defaultValue);
};
}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCTrigger {
public:
    virtual ~CCTrigger();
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
    virtual int ReadFields(void* gff, void* structHandle, unsigned int flags);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void* a);
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual int LoadFromStruct(void* saveStruct);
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
    virtual int Load(void* gff, void* gffStruct, void* mode);
    virtual int LoadTemplate(void* templateStruct, bool flag, int unused);
    virtual unsigned int GetDataClass();
    virtual void vf1CC();
    virtual void vf1D0();
    virtual void vf1D4();
    virtual void vf1D8();
    virtual void vf1DC();
    virtual void vf1E0();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    char pad0[0xb8 - 4];
    std::wstring tagText;
};

// FUNCTION: 0x0079A1D0
int CCTrigger::Load(void* gff, void* gffStruct, void* mode)
{
    unsigned int* structHandle = (unsigned int*)gffStruct;
    ResRef local54;
    int result = 0;
    this->vf68();
    if (*(int*)mode != 0) {
        local54.CopyLowered(CResRef(((Gff4::BlockRef*)mode)->GetStringById(3, ECBase::ECString(L""))));
        if (local54.IsNotEmpty()) {
            result = this->LoadTemplate(&local54, true, 0);
        }
        result |= this->LoadFromStruct(mode);
    } else if (gff != 0) {
        int success;
        local54.CopyLowered(((CResGFF*)gff)->ReadFieldCResRef(structHandle, (char*)"TemplateResRef", &success, ResRef("")));
        if (success != 0) {
            result = this->LoadTemplate(&local54, false, 0);
        }
        result |= this->ReadFields(gff, structHandle, 2);
    }
    SmartData::Attribute* attr = (SmartData::Attribute*)((char*)this + 4);
    int id = attr->Get();
    g_clientExoApp->GetModule()->SetNamedSlot((ECBase::ECString*)&this->tagText, id);
    std::wstring text;
    ECBase::ECString::Format(&text, (unsigned short*)L"(%u)%ls", attr->Get(), tagText.c_str());
    vf70((void*)text.c_str());
    vf64();
    return result;
}



