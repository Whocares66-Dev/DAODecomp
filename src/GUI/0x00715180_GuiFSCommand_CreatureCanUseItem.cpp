// Candidate for 0x00715180 GuiFSCommand::CreatureCanUseItem. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};

class ios_base {
public:
    void clear(int state, bool reraise);
};

template<class C> class char_traits {
};

template<class C, class T> class basic_istream {
public:
    int pad[2];
    void operator>>(unsigned int& value);
};

template<class C, class T> class basic_ostream {
public:
    int pad[2];
};

basic_ostream<wchar_t, char_traits<wchar_t> >& operator<<(basic_ostream<wchar_t, char_traits<wchar_t> >& os, const char* text);

class wstringstream {
public:
    wstringstream();
    ~wstringstream();
    basic_istream<wchar_t, char_traits<wchar_t> > in;
    basic_ostream<wchar_t, char_traits<wchar_t> > out;
    int pad[(0x88 - 16) / 4];
};
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class CCItem {
public:
    int pad;
};

class CCCreature {
public:
    bool ForScript_CanUseItem(CCItem* item);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct GFxValueStub {
    int type;
    int pad;
    double num;
};

class GuiFSCommand {
public:
    static void CreatureCanUseItem(GuiMovie* movie, const char* name);
};

__forceinline char* GetStreamIos(std::wstringstream* ss)
{
    char* self = (char*)ss;
    return self + ((int*)(*(int**)self))[1];
}

// FUNCTION: 0x00715180
void GuiFSCommand::CreatureCanUseItem(GuiMovie* movie, const char* name)
{
    std::wstring fallback(name);
    std::wstringstream ss;
    int rdbuf = *(int*)(GetStreamIos(&ss) + 0x28);
    int state = rdbuf ? 0 : 4;
    ((std::ios_base*)GetStreamIos(&ss))->clear(state, false);
    std::operator<<(ss.out, name);
    unsigned int id = 0xffffffff;
    ss.in.operator>>(id);
    unsigned int cid = 0xffffffff;
    ss.in.operator>>(cid);
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(id);
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(cid);
    if (creature != 0 && item != 0) {
        int canUse = creature->ForScript_CanUseItem(item);
        GFxValueStub val;
        val.num = (double)canUse;
        val.type = 3;
        movie->SetFSCommandReturnValue((int)&val);
    }
}
