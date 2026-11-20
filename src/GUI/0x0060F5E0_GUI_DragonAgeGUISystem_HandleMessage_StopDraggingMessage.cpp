#include <windows.h>

namespace std {
template<class T> class vector {
public:
    bool empty();
    T& back();
    int pad[3];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

namespace GUI {

class ScaleformManager {
public:
    char pad0[0x80];
    std::vector<GuiMovie*> movies;
    void* FindMovie(const std::wstring& name);
    void StopDragging(void* movie);
};

class SubObj194 {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int v);
    char pad[0x9c];
};

class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void vf4();
    char pad0[0x11c];
    ScaleformManager* scaleformManager;
    char pad1[0x194 - 0x124];
    SubObj194 sub194;
    GuiMovie* unk234;

    bool HandleMessage_StopDraggingMessage(void* message);
};

}

struct InvokeArg {
    int type;
    int unk4;
    bool value;
    int unkC;
    __forceinline void Set(bool b) { type = 2; value = b; }
};

struct DragMsg {
    char pad[4];
    bool flag;
};

__forceinline const std::wstring& Ref(const std::wstring& t) { return t; }

// FUNCTION: 0x0060F5E0
bool GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage(void* message)
{
    sub194.vf54(0);
    ScaleformManager* mgr = scaleformManager;
    GuiMovie* m = 0;
    if (!mgr->movies.empty()) m = mgr->movies.back();
    if (!m) m = unk234;
    InvokeArg arg;
    if (m) {
        arg.Set(((DragMsg*)message)->flag);
        m->Invoke("Behaviour.DragAndDropable.StopExternalDrag", 0, &arg, 1);
    }
    {
        scaleformManager->StopDragging(scaleformManager->FindMovie(L"Tooltips"));
    }
    unk234 = 0;
    return true;
}
