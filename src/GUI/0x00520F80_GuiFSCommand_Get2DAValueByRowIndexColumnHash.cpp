// Candidate for 0x00520F80 GuiFSCommand::Get2DAValueByRowIndexColumnHash.

namespace std {
class ios_base {
public:
    void clear(int state, bool reraise);
    ~ios_base();
    int pad[0xa];
    int state;
    int tail;
};

class wvirtual : virtual public ios_base {};
class wprefix {
public:
    int vb;
};

template<class T> class char_traits;
template<class T, class Traits> class basic_istream {
public:
    int vb;
    basic_istream& operator>>(int& value);
    basic_istream& operator>>(unsigned int& value);
};

class wostream {
public:
    int vb;
};

typedef basic_istream<wchar_t, char_traits<wchar_t> > wistream;
class wstringstream : public wistream, public wprefix, public wostream {
public:
    int sb[0x13];
    ios_base ios;
    wstringstream();
    ~wstringstream();
};

wostream& operator<<(wostream& os, const char* text);

class wstring {
public:
    wstring();
    ~wstring();
    char proxy[4];
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned capacity;
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual int FindColumn(unsigned int columnHash);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct Rules {
    int pad0;
    GdaStore* gdaStore;
};

class GuiTable;

class ScriptBackend {
public:
    void ForScript_IntToString(int v);
};

void Gui_Get2DACellAsString(GuiTable* table, ScriptBackend* out, int row, int column);

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

extern Rules* g_rules;

struct FSValue {
    int type;
    int unk4;
    const wchar_t* data;
    int unk12;
};

class GuiFSCommand {
public:
    static void Get2DAValueByRowIndexColumnHash(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x00520F80
void GuiFSCommand::Get2DAValueByRowIndexColumnHash(GuiMovie* movie, const char* name)
{
    std::wstringstream ss;
    std::ios_base* ios = (std::wvirtual*)&ss;
    int state = ios->state;
    int flags = state ? 0 : 4;
    ios->clear(flags, false);
    std::operator<<(ss, name);
    int tableId = 0;
    ss >> tableId;
    int row = 0;
    ss >> row;
    unsigned int columnHash = 0;
    ss >> columnHash;
    std::wstring result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        int column = src->FindColumn(columnHash);
        if (column != -1) {
            Gui_Get2DACellAsString((GuiTable*)src, (ScriptBackend*)&result, row, column);
        }
    }
    FSValue v;
    const wchar_t* p = result.ptr;
    if (result.capacity < 8) {
        p = result.buf;
    }
    v.type = 5;
    v.data = p;
    movie->SetFSCommandReturnValue((int)&v);
}
