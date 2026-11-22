// Candidate for 0x00715F70 GuiFSCommand::FirstPrereqOf.

#include "std/basic_ios.h"  // verified class header (tools/adopt.py)
// The command label uses the game's narrow-to-wide constructor and the
// VC8 wide-string storage supplied by the standard header.
namespace GuiCommandDetail {
class basic_string : public std::wstring {
public:
    basic_string(const char* text);
    ~basic_string();
};
}

namespace std {
void operator<<(wostream& os, const char* text);

template<class C, class T>
class basic_istream : public virtual basic_ios<C, T> {
public:
    void* operator>>(unsigned int& value);
};

template<class C, class T, class A>
class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();
    int pad[34];
};
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

namespace GuiAbilityRecords { unsigned int __cdecl FindPrereqRoot(unsigned int abilityId, int maxSteps); }

class GuiFSCommand {
public:
    static void FirstPrereqOf(GuiMovie* movie, const char* name);
};

struct FsValue {
    int type;
    int unk4;
    double number;
};

// FUNCTION: 0x00715F70
void GuiFSCommand::FirstPrereqOf(GuiMovie* movie, const char* name)
{
    GuiCommandDetail::basic_string label(name);
    std::basic_stringstream<wchar_t, int, int> ss;
    char* base = (char*)&ss;
    std::ios_base* ios = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)base;
    void* buf = *(void**)((char*)ios + 0x28);
    int state = buf == 0 ? 4 : 0;
    ios->clear(state, false);
    std::operator<<(*(std::wostream*)&ss.pad[2], name);
    unsigned int id = 0;
    ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)base)->operator>>(id);
    int root = (int)GuiAbilityRecords::FindPrereqRoot(id, 0x14);
    FsValue v;
    double d = (double)root;
    if (root < 0)
        d = d + 4294967296.0;
    v.number = d;
    v.type = 3;
    movie->SetFSCommandReturnValue((int)&v);
}
