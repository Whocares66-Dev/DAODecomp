namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad1;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    unsigned size;
    unsigned capacity;
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientOptions {
public:
    int pad0[0x674 / 4];
    Stub stub674;
};

class CTlkTable {
public:
    int pad0[7];
    unsigned char flag1c;
    unsigned char GetString(unsigned id, std::wstring* out, int flag);
};

__forceinline bool lookup(CTlkTable* table, unsigned id, unsigned char flag, std::wstring* s) {
    table->flag1c = flag;
    return table->GetString(id, s, 0);
}
extern CTlkTable* g_tlkTable;
extern CClientOptions* g_ClientOptions;

class LocString {
public:
    LocString& operator=(const LocString& other);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    void Resolve();
};

// FUNCTION: 0x004D1D50
void LocString::Resolve()
{
    std::wstring s;
    if (g_tlkTable != 0) {

        if (lookup(g_tlkTable, stringId, tlkFlag, &s)) {
            text = s;
            if (g_ClientOptions != 0 && g_ClientOptions->stub674.GetByte_0xC() != 0
                && (int)stringId != -1 && stringId != 0 && text.size != 0) {
                std::wstring copy(text);
                const wchar_t* p = copy.storage.ptr;
                if (copy.capacity < 8)
                    p = copy.storage.buf;
                ECBase::ECString::Format(&text, (unsigned short*)L"{%u - %ls}", stringId, p);
            }
            resolved = 1;
            hasText = 1;
            return;
        }
    }
    ((ECBase::ECString*)&text)->Assign(L"");
    resolved = 0;
    hasText = 0;
}

