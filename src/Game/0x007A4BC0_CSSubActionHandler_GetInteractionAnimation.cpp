
// Candidate for 0x007A4BC0 CSSubActionHandler::GetInteractionAnimation. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int unk0;
    wchar_t *ptr;
    char pad8[16];
    unsigned int capacity;
    wstring();
    wstring(const char *text);
    ~wstring();
    wstring &operator=(const wstring &other);
    const wchar_t *c_str() const { return capacity >= 8 ? ptr : (const wchar_t *)&ptr; }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    ECString() {}
    ECString(const char* s) : text(s) {}
    ECString& operator=(const ECString& other) { text = other.text; return *this; }
    const wchar_t* c_str() const { return text.c_str(); }
    static void __cdecl Format(void *dest, unsigned short *format, ...);
    unsigned int Crc32();
};
}

class C2DASource {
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
    virtual void GetIntByRowId(int rowId, unsigned int column, int *out);
};

class GdaStore {
public:
    C2DASource *FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore *gdaStore;
};

extern CRules *g_rules;

class CSSubActionHandler {
public:
    static int __cdecl GetInteractionAnimation(unsigned int param1, char param2, int param3, int param4, int param5);
};

// FUNCTION: 0x007A4BC0
int __cdecl CSSubActionHandler::GetInteractionAnimation(unsigned int param1, char param2, int param3, int param4, int param5)
{
    int result = 0;
    unsigned int columnHash;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(param1);
    if (table != 0) {
        columnHash = 0;
        switch (param3) {
        case 0:
            columnHash = (param2 != 0 ? 0x38ab293e + 0x57bc1d1b : 0x57bc1d1b);
            break;
        case 1: {
            ECBase::ECString name;
            if (param2 == 0) {
                name = ECBase::ECString("sync");
            }
            ECBase::ECString ecs;
            ECBase::ECString::Format(&ecs, (unsigned short *)L"pose%s%d", name.c_str(), param5);
            columnHash = ((ECBase::ECString *)&ecs)->Crc32();
            break;
        }
        case 2:
            columnHash = (param2 != 0 ? 0x700e427f + 0xa717b7e2 : 0xa717b7e2);
            break;
        }
        table->GetIntByRowId(param4, columnHash, &result);
    }
    return result;
}

