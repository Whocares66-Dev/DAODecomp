// Candidate for 0x007160B0 GuiFSCommand::GetObjectNameByID.

#include <sstream>
#define LOCSTRING_GETTEXT_REF
#include <LocString.h>

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class Stub {
public:
    void* GetAddress_0xC();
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

// LTCG: the exe constructs the wstringstream by calling 0x004D2A20 with no arguments, a whole-program
// specialization of basic_stringstream(openmode) with the mode and the virtual-base flag folded in; per file VC8
// pushes both (4 bytes more, which shifts the rest). Otherwise this compiles to the original. Set aside for the
// whole-program build instead of matching through a fake stream class.
// FUNCTION: 0x007160B0
void GuiFSCommand::GetObjectNameByID(GuiMovie* movie, const char* name)
{
    unsigned id;
    struct {
        int type;
        int unk4;
        const wchar_t* str;
        int unkC;
    } v;
    ECBase::ECString tmp(name);
    std::wstringstream ss;
    ss.clear();
    ss << name;
    id = 0xffffffff;
    ss >> id;
    int obj = g_clientExoApp->GetObjectById(id);
    ECBase::ECString result(L"");
    if (obj != 0) {
        void* loc = ((Stub*)(obj + 0xd4))->GetAddress_0xC();
        result = ((LocString*)loc)->GetText();
    }
    const wchar_t* s = result.c_str();
    v.type = 5;
    v.str = s;
    movie->SetFSCommandReturnValue((int)&v);
}
