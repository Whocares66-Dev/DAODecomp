#include "std/basic_ios.h"  // verified class header (tools/adopt.py)
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<class C, class T> class basic_istream : public virtual basic_ios<C,T> { public: int count; void operator>>(unsigned int&); };
template<class C, class T> class basic_ostream { public: int* vb; };
template<class C, class T, class A> class basic_stringstream {
public:
 basic_stringstream(); ~basic_stringstream();
 basic_istream<C,T> in; basic_ostream<C,T> out; int buffer[18];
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
 std::wstring label((const wchar_t*)name);
 std::basic_stringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > ss;
 ss.in.clear();
 std::operator<<(*(std::wostream*)((char*)&ss + 8), name);
 unsigned int id = 0xffffffff; ss.in >> id;
 unsigned int level = 0; ss.in >> level;
 CCCreature* creature = g_clientExoApp->GetCreatureById(id);
 if (creature) { CCCreatureStats* stats = creature->stats.Get(); if (stats) {
 FSReturnValue ret; ret.type = 0; ret.value = stats->IsAbilityAvailable(level); ret.type = 2; movie->SetFSCommandReturnValue((int)&ret);
 } }
}




