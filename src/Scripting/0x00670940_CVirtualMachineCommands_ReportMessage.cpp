// The legacy narrow-string constructor is absent from the verified header.
#include <xstring>
#pragma push_macro("size_type")
#define size_type size_type; basic_string(const char*) __pragma(pop_macro("size_type"))
#include "ECBase/ECString.h"

struct ReportString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    __forceinline ReportString(const char* text) { value().textref().basic_string::basic_string(text); }
    __forceinline ~ReportString() { value().~ECString(); }
};
class AIMaster {
public:
    void AppendCommaText(void* text);
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    void ReportMessage(void* text);
};

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(void* text)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    bool differs;
    {
        ReportString empty("");
        differs = ((ECBase::ECString*)text)->operator!=(&empty.value());
    }
    if (differs) {
        master->AppendCommaText(text);
    }
}
