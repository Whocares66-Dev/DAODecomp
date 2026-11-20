#include <string.h>
// Candidate for 0x0051F6E0 GuiFSCommand::SetValueUnicode. Check: python tools/daocheck.py <this file>

void __cdecl operator delete(void* p) throw();

class ECMemory {
public:
    static void __cdecl Free(void* p);
};

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
    wstring();
    wstring(const char* text);
    ~wstring();
    void resize(unsigned n);
    wchar_t* data() { if (capacity >= 8) return *(wchar_t**)buf; return buf; }
};

class string {
public:
    int unk0;
    char buf[16];
    unsigned size;
    unsigned capacity;
    string(const char* text) {
        capacity = 15;
        size = 0;
        buf[0] = 0;
        assign(text, strlen(text));
    }
    ~string() throw() {
        if (capacity >= 16) {
            operator delete(*(char**)buf);
        }
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
    void assign(const char* p, unsigned n);
    unsigned find(const char* s, unsigned pos, unsigned n) const;
    string substr(unsigned off, unsigned n) const;
    const char* c_str() const {
        if (capacity >= 16) return *(char**)buf;
        return buf;
    }
};
}

namespace GUTF8Util {
int __stdcall GetLength(const char* utf8, int bytes);
void __stdcall DecodeString(unsigned short* dst, const char* utf8, int bytes);
}

namespace SmartData {
class Attribute {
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
    virtual void SetValueW(const std::wstring& v);
};
extern char g_nullAttribute;

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const std::wstring& name, int zero);
};
}

class GuiFSCommand {
public:
    static void SetValueUnicode(int unused, const char* text);
};

// FUNCTION: 0x0051F6E0
void GuiFSCommand::SetValueUnicode(int unused, const char* text)
{
    char sep[4];
    std::string s(text);
    sep[0] = ' ';
    unsigned sp = s.find(sep, 0, 1);
    std::string name = s.substr(0, sp);
    std::string value = s.substr(sp + 1, 0xffffffff);
    int len = GUTF8Util::GetLength(value.c_str(), -1);
    std::wstring wv;
    wv.resize(len);
    GUTF8Util::DecodeString((unsigned short*)wv.data(), value.c_str(), -1);
    SmartData::Attribute* a = SmartData::TokenManager::Get()->Find(std::wstring(name.c_str()), 0);
    if (a != 0 && (void*)a != (void*)&SmartData::g_nullAttribute) {
        a->SetValueW(wv);
    }
}
