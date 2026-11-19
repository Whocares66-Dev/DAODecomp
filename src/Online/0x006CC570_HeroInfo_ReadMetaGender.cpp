namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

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
    void* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    unsigned int r[4];
    void* GetTemplateView(void* out);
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
    virtual void vf8();
    virtual void vf9();
    virtual bool GetIntByRowId(int rowId, unsigned int colId, int* out);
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
    void ReadMetaGender(Gff4::StructReader reader, LocString* dest);
};

// FUNCTION: 0x006CC570
void HeroInfo::ReadMetaGender(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    dest = 0;

    struct { unsigned int q[4]; } view;
    void* field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a4);
    int rowId = reader.ReadDword(field, (unsigned int*)&dest);
    C2DASource* table = g_rules->gdaStore->FindTable(0x5c);
    if (table != 0) {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value)) {
            *out = LocString(value);
        }
    }
}
