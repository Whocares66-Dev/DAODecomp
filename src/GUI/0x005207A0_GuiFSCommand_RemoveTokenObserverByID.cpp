namespace std {
template<class T> struct char_traits {};
class ios_base {
public:
    void clear(int state, bool reraise);
    int pad0[9];
};
template<class C, class T> class basic_istream {
public:
    void* operator>>(unsigned int& value);
};
class wostream {
public:
    int pad0[2];
};
class wstringstream {
public:
    wstringstream();
    ~wstringstream();
    int pad0[0x88 / 4];
};
void* operator<<(wostream& stream, const char* text);
}

typedef std::basic_istream<wchar_t, std::char_traits<wchar_t> > wistream_t;

class GuiMovie {
public:
    void RemoveTokenObserverByID(unsigned int id);
};

class GuiFSCommand {
public:
    static void RemoveTokenObserverByID(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x005207A0
void GuiFSCommand::RemoveTokenObserverByID(GuiMovie* movie, const char* name)
{
    unsigned int id;
    std::wstringstream ss;
    char* base = (char*)&ss + (*(int**)&ss)[1];
    std::ios_base* ios = (std::ios_base*)base;
    void* rdbuf = *(void**)(base + 0x28);
    int state = rdbuf != 0 ? 0 : 4;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)((char*)&ss + 8), name);
    id = 0;
    ((wistream_t*)&ss)->operator>>(id);
    movie->RemoveTokenObserverByID(id);
}
