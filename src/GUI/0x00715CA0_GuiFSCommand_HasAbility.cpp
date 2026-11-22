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
class CCCreature;
class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class CCCreatureStats {
public:
    bool HasAbility(unsigned int ability, int abilityType);
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute stats;
};

class GuiFSCommand {
public:
    static void HasAbility(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x00715CA0
void GuiFSCommand::HasAbility(GuiMovie* movie, const char* name)
{
    std::wstring text((const wchar_t*)name);
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    ss.in.clear();
    std::operator<<(*(std::wostream*)((char*)&ss + 8), name);
    unsigned int id = 0xffffffff;
    ss.in >> id;
    unsigned int ability = 0;
    ss.in >> ability;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        CCCreatureStats* stats = creature->stats.Get();
        if (stats != 0) {
            bool b = stats->HasAbility(ability, 0);
            int value = (int)b;
            struct FSValue { int type; int pad; double d; } ret;
            ret.type = 3;
            ret.d = (double)value;
            movie->SetFSCommandReturnValue((int)&ret);
        }
    }
}




