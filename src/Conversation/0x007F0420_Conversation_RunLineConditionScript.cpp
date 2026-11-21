#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t bx[8];
    int pad0;
    int size;
    int pad1;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class CVirtualMachine {
public:
    int RunScript(std::wstring* script, unsigned int ownerId, int a, int b);
    int GetReturnInteger(int* outType, int* outValue);
};

class CClientExoApp {
public:
    char pad0[0x210];
    int conversationParameter;
    unsigned char conversationAmbient;
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class Conversation {
public:
    char pad0[0x20];
    void* dlgData;
    unsigned int dlgSize;
    unsigned int ownerId;
    void* GetLineConditionScript(unsigned int line);
    int GetLineConditionScriptParameter(unsigned int line);
    Gff4::StructReader* GetLine(void* out, unsigned int index);
    bool RunLineConditionScript(int line);
    __forceinline unsigned char ReadLineAmbient(int line) {
        unsigned char defaultValue = 0;
        int out1[4], out2[4];
        Gff4::StructReader* reader = GetLine(out1, line);
        void* field = ((Gff4::TemplateView*)reader->GetTemplateView(out2))->FindFieldById(0x2faf);
        return reader->ReadByte(field, &defaultValue);
    }
};

// FUNCTION: 0x007F0420
bool Conversation::RunLineConditionScript(int line)
{
    Conversation* dlg = reinterpret_cast<Conversation*>(&dlgData);
    int retValue;
    int retType;
    std::wstring script((const wchar_t*)dlg->GetLineConditionScript(line));
    bool result = false;
    g_clientExoApp->conversationParameter = dlg->GetLineConditionScriptParameter(line);
    bool ambient = dlg->ReadLineAmbient(line) != 0;
    g_clientExoApp->conversationAmbient = ambient;
    if (script.size == 0) {
        return true;
    }
    std::wstring* sp = &script;
    int ret = g_pVirtualMachine->RunScript(sp, ownerId, 1, -1);
    if (ret == 1) {
        if (g_pVirtualMachine->GetReturnInteger(&retType, &retValue) != 0 && retType == 3) {
            result = retValue != 0;
        }
    }
    return result;
}

