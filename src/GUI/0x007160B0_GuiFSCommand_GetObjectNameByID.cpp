// Candidate for 0x007160B0 GuiFSCommand::GetObjectNameByID.

#include "WideStringStream.h"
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

// The stream is the engine's WideStringStream (constructor 0x004D2A20 and destructor 0x004D2640, out of line).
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
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << name;
    id = 0xffffffff;
    ss.stream >> id;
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
