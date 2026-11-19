// Candidate for 0x007160B0 GuiFSCommand::GetObjectNameByID.

namespace std {
template<class C> struct char_traits {};
template<class C> struct allocator {};

class ios_base {
public:
    void clear(int state, bool reraise);
    char unk0[0x28];
    void* unk28;
};

class wstring {
public:
    wstring(const char* text);
    wstring(const wchar_t* text);
    ~wstring();
    void operator=(const wchar_t* text);
    wchar_t* c_str() { wchar_t* p = *(wchar_t**)buf; if (capacity < 8) p = buf; return p; }
private:
    int unk0;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
};

class wostream {
public:
    char pad[4];
};

template<class C, class T> class basic_istream {
public:
    basic_istream<C, T>& operator>>(unsigned int& value);
};

template<class C, class T, class A> class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();
    int pad[0x88 / 4];
};

wostream& operator<<(wostream& stream, const char* text);
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class Stub {
public:
    void* GetAddress_0xC();
};

class LocString {
public:
    void* GetText();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GuiFSCommand {
public:
    static void GetObjectNameByID(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x007160B0
void GuiFSCommand::GetObjectNameByID(GuiMovie* movie, const char* name)
{
    unsigned id;
    struct {
        int type;
        int unk4;
        wchar_t* str;
        int unkC;
    } v;
    std::wstring tmp(name);
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    char* ssp = (char*)&ss;
    std::ios_base* ios = (std::ios_base*)(ssp + *(int*)(*(char**)ssp + 4));
    int state = ios->unk28 ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)(ssp + 8), name);
    id = 0xffffffff;
    ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)ssp)->operator>>(id);
    int obj = g_clientExoApp->GetObjectById(id);
    std::wstring result(L"");
    if (obj != 0) {
        void* loc = ((Stub*)(obj + 0xd4))->GetAddress_0xC();
        result = (const wchar_t*)((LocString*)loc)->GetText();
    }
    wchar_t* s = result.c_str();
    v.type = 5;
    v.str = s;
    movie->SetFSCommandReturnValue((int)&v);
}
