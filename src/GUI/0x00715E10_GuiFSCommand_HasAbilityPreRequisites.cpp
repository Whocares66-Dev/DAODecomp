namespace std {
class wstring { public: wstring(const char*); ~wstring(); private: wchar_t* ptr; unsigned size, capacity; wchar_t buf[8]; };
template<class C> struct char_traits {};
template<class C> struct allocator {};
class ios_base { public: void clear(int, bool); int pad[10]; };
template<class C, class T> class basic_ios : public ios_base { public: void* rdbuf() const { return buf; } void reset() { int state = rdbuf() ? 0 : 4; ios_base::clear(state, false); } void* buf; };
template<class C, class T> class basic_istream : public virtual basic_ios<C,T> { public: int count; void operator>>(unsigned int&); };
template<class C, class T> class basic_ostream { public: int* vb; };
typedef basic_ostream<wchar_t, char_traits<wchar_t> > wostream;
template<class C, class T, class A> class basic_stringstream {
public:
 basic_stringstream(); ~basic_stringstream();
 basic_istream<C,T> in; basic_ostream<C,T> out; int buffer[20];
};
void* operator<<(wostream&, const char*);
}
class CCCreatureStats { public: bool IsAbilityAvailable(unsigned int); };
namespace SmartData { class Attribute { public: CCCreatureStats* Get(); }; }
class CCCreature { public: char pad[0x7c4]; SmartData::Attribute stats; };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class GuiMovie { public: void SetFSCommandReturnValue(int); };
struct FSReturnValue { int type; int unk4; bool value; int unkC; };
class GuiFSCommand { public: static void HasAbilityPreRequisites(GuiMovie*, const char*); };
// FUNCTION: 0x00715E10
void GuiFSCommand::HasAbilityPreRequisites(GuiMovie* movie, const char* name) {
 std::wstring label(name);
 std::basic_stringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > ss;
 ss.in.reset();
 std::operator<<(*(std::wostream*)((char*)&ss + 8), name);
 unsigned int id = 0xffffffff; ss.in >> id;
 unsigned int level = 0; ss.in >> level;
 CCCreature* creature = g_clientExoApp->GetCreatureById(id);
 if (creature) { CCCreatureStats* stats = creature->stats.Get(); if (stats) {
 FSReturnValue ret; ret.type = 0; ret.value = stats->IsAbilityAvailable(level); ret.type = 2; movie->SetFSCommandReturnValue((int)&ret);
 } }
}




