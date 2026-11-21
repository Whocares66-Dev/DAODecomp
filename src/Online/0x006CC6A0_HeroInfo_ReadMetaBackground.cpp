namespace std {
struct wstring {
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
struct ECString {
    unsigned int Crc32();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class LocString {
public:
    LocString();
    LocString(unsigned int stringId);
    LocString& operator=(const LocString& other);
    __forceinline LocString* CopyTo(LocString* d) const {
        d->resolved = resolved;
        d->stringId = stringId;
        d->text = text;
        d->tlkFlag = tlkFlag;
        d->hasText = hasText;
        d->isLiteral = isLiteral;
        return d;
    }
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

namespace Gff4 {
struct TemplateView {
    unsigned int data[4];
    void* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    unsigned int r[4];
    TemplateView GetTemplateView();
    int ReadDword(void* field, unsigned int* out);
};
}

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual bool GetStringByRowId(int rowId, unsigned int colId, std::wstring* out);
    virtual void vf9();
    virtual unsigned char GetIntByRowId(int rowId, unsigned int colId, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class HeroInfo {
public:
    void ReadMetaBackground(Gff4::StructReader reader, LocString* dest);
};

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int*)buffer = 0;
    void* field = reader.GetTemplateView().FindFieldById(0x41a5);
    int id1 = reader.ReadDword(field, (unsigned int*)buffer);
    *(unsigned int*)buffer = 0;
    field = reader.GetTemplateView().FindFieldById(0x41a6);
    int rowId = reader.ReadDword(field, (unsigned int*)buffer);
    C2DASource* t1 = g_rules->gdaStore->FindTable(5);
    C2DASource* t2 = g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0) {
        std::wstring key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key)) {
            int value;
            bool ok = t2->GetIntByRowId(rowId, ((ECBase::ECString*)&((String*)&key)->ToLowerAscii())->Crc32(), &value);
            if (ok) {
                *out = LocString(value);
            }
        }
    }
}



