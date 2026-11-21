namespace std {
class wstring { public: wstring(const char*); ~wstring(); private: wchar_t* ptr; unsigned size, capacity; wchar_t buf[8]; };
class ios_base { public: void clear(int, bool); ~ios_base(); };
template<class T> struct char_traits {}; template<class T, class Traits> class basic_istream { public: basic_istream& operator>>(unsigned&); }; typedef basic_istream<wchar_t, char_traits<wchar_t> > wistream;
class wostream {};
wostream& operator<<(wostream&, const char*);
class wstringstream : public ios_base { public: wstringstream(); int* vbptr; int pad[33]; };
}
class Core { public: template<class T> bool VectorContains(const T*); };
class CCCreatureStats { public: char pad[0xf8]; Core activeModalAbilities; };
namespace SmartData { class Attribute { public: CCCreatureStats* Get(); }; }
class CCCreature { public: char pad[0x7c4]; SmartData::Attribute stats; };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class GuiMovie { public: void SetFSCommandReturnValue(int); };
class GuiFSCommand { public: static void IsModalAbilityActive(GuiMovie*, const char*); };
struct FSValue { int type; int unk4; union { bool flag; double num; }; };
// FUNCTION: 0x00716250
void GuiFSCommand::IsModalAbilityActive(GuiMovie* movie, const char* name) {
    std::wstring key(name);
    std::wstringstream ss;
    std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vbptr[1]);
    int state = *(int*)((char*)ios + 0x28) == 0 ? 4 : 0;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)((char*)&ss + 8), name);
    unsigned id = 0xffffffff;
    ((std::wistream*)&ss)->operator>>(id);
    unsigned cc = 0;
    ((std::wistream*)&ss)->operator>>(cc);
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    FSValue v;
    if (creature) {
        CCCreatureStats* stats = creature->stats.Get();
        unsigned value = cc;
        value = stats->activeModalAbilities.VectorContains(&value);
        v.type = 3;
        v.num = (double)(int)value;
        movie->SetFSCommandReturnValue((int)&v);
    } else { v.type = 2; v.flag = false; movie->SetFSCommandReturnValue((int)&v); }
}

