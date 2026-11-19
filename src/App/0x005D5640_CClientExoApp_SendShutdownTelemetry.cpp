#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const char* text);
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* text, int d);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetOnlineFeatures();
};

class GuiSystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void* vfunc24(int kind);
};

class TelemetrySource {
public:
    char pad0[0xc0];
    void* value;
};

class CClientExoApp {
public:
    void SendShutdownTelemetry();
private:
    char pad0[0xfc];
    unsigned int pausedTotal;
    char pad1[0x158 - 0x100];
    GuiSystem* guiSystem;
};

// FUNCTION: 0x005D5640
void CClientExoApp::SendShutdownTelemetry()
{
    if (EclipseGame::Get() != 0) {
        GuiSystem* gui = guiSystem;
        if (gui != 0) {
            TelemetrySource* src = (TelemetrySource*)gui->vfunc24(0x17);
            if (src != 0) {
                std::wstring a;
                src = (TelemetrySource*)src->value;
                ECBase::ECString::Format(&a, (unsigned short*)L"%d", src);
                ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x43544143, &a, 0);
            }
        }
        std::wstring b;
        ECBase::ECString::Format(&b, (unsigned short*)L"%u", (void*)pausedTotal);
        ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x43504155, &b, 0);
        std::wstring c("");
        ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x53485444, &c, 0);
    }
}
