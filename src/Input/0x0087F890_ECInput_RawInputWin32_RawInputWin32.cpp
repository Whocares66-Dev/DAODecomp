#include "ECInput/IRawInput.h"
// Candidate for 0x0087F890 ECInput::RawInputWin32::RawInputWin32. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern "C" int __stdcall DirectInput8Create(void* hinst, unsigned int dwVersion, const void* riidltf, void** ppvOut, void* punkOuter);

extern int DAT_00b47ea4;
extern int DAT_00b47e44;
extern int DAT_00b47e2c;
extern int DAT_00b47e54;
extern int DAT_00b47c24;

class Window {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* GetHWND() const = 0;
    char pad4[0x40];
    void* hInstance;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    Window* GetWindow() const { return unkC8; }
    char pad0[0xc8];
    Window* unkC8;
};

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void reserve(unsigned int count);
    void FUN_0087EA20(unsigned int count);
    int pad[4];
};

template<class T> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        int pad[2];
        char unk14;
        char isNil;
    };
    struct iterator {
        void* cont;
        void* node;
    };
    Node* _Buynode();
    iterator erase(iterator first, iterator last);
};

template<class K, class V> class map : public _Tree<int> {
public:
    map() {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk10 = 0;
    }
    iterator Begin() {
        iterator it;
        it.cont = this;
        it.node = *(void**)head;
        return it;
    }
    iterator End() {
        iterator it;
        it.cont = this;
        it.node = head;
        return it;
    }
    ~map();
    int unk0;
    Node* head;
    int size;
    int unkC;
    int unk10;
    __declspec(noalias) V& operator[](const K& key);
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace ECInput {

struct Event {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    Event();
};

class IDirectInputDevice8 {
public:
    virtual int __stdcall QueryInterface(void* riid, void** out);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall GetCapabilities(void* caps);
    virtual int __stdcall EnumObjects(void* callback, void* ref, unsigned flags);
    virtual int __stdcall GetProperty(void* guid, void* prop);
    virtual int __stdcall SetProperty(void* guid, void* prop);
    virtual int __stdcall Acquire();
    virtual int __stdcall Unacquire();
    virtual int __stdcall GetDeviceState(unsigned cbData, void* data);
    virtual int __stdcall GetDeviceData(unsigned cbObjectData, void* rgdod, unsigned* pdwInOut, unsigned dwFlags);
    virtual int __stdcall SetDataFormat(const void* lpdf);
    virtual int __stdcall SetEventNotification(void* hEvent);
    virtual int __stdcall SetCooperativeLevel(void* hwnd, unsigned dwFlags);
};

class IDirectInput8 {
public:
    virtual int __stdcall QueryInterface(void* riid, void** out);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall CreateDevice(const void* rguid, IDirectInputDevice8** lplpDirectInputDevice, void* pUnkOuter);
};

class RawInputWin32 : public IRawInput {
public:
    RawInputWin32();
    virtual ~RawInputWin32();
    virtual void Poll(void* sink);
    virtual void GetInputState(unsigned int* word, void* out);
    virtual bool Acquire();
    void RefreshDeviceStates();

    volatile int cursorX;
    volatile int cursorY;
    volatile int unkC;
    volatile int unk10;
    volatile int mouseX;
    int mouseY;
    IDirectInput8* unk1C;
    IDirectInputDevice8* keyboard;
    IDirectInputDevice8* mouse;
    bool unk28;
    bool skipKeyboardRead;
    bool pendingEventSet;
    Event pendingEvent;
    bool keyboardOk;
    unsigned char keyboardState[0x100];
    char pad13D[3];
    std::vector<unsigned short> typedCharacters;
    std::vector<Event> windowKeyEvents;
    std::map<unsigned int, int> lastPressTime;
    int unk174;
    bool cursorInside;
    bool mouseOk;
    char pad17A[2];
    unsigned char mouseState[0x14];
};

}

// FUNCTION: 0x0087F890
ECInput::RawInputWin32::RawInputWin32()
    : cursorX(0)
    , cursorY(0)
    , unkC(0)
    , unk10(0)
    , mouseX(0)
    , mouseY(0)
    , skipKeyboardRead(false)
    , pendingEvent()
    , keyboardOk(false)
    , typedCharacters(0)
    , windowKeyEvents(0)
    , lastPressTime()
    , unk174(0)
    , cursorInside(true)
    , mouseOk(false)
{
    typedCharacters.reserve(0x14);
    windowKeyEvents.FUN_0087EA20(0x14);
    pendingEventSet = false;
    unk28 = true;
    keyboard = 0;
    mouse = 0;
    unk1C = 0;

    void* hInst = EclipseGame::Get()->unkC8->hInstance;
    if (DirectInput8Create(hInst, 0x800, &DAT_00b47ea4, (void**)&unk1C, 0) < 0) {
        unk28 = false;
    }

    struct {
        unsigned int dwSize;
        unsigned int dwHeaderSize;
        unsigned int dwObj;
        unsigned int dwHow;
        unsigned int dwData;
    } dipdw;
    dipdw.dwSize = 0x14;
    dipdw.dwHeaderSize = 0x10;
    dipdw.dwObj = 0;
    dipdw.dwHow = 0;
    dipdw.dwData = 0x400;

    if (unk28 && unk1C->CreateDevice(&DAT_00b47e44, &keyboard, 0) < 0) {
        unk28 = false;
    }
    if (unk28 && keyboard->SetDataFormat(&DAT_00b47e2c) < 0) {
        unk28 = false;
    }
    if (unk28) {
        void* hwnd = EclipseGame::Get()->GetWindow()->GetHWND();
        if (keyboard->SetCooperativeLevel(hwnd, 6) < 0) {
            unk28 = false;
        }
    }
    if (unk28 && keyboard->SetProperty((void*)1, &dipdw) < 0) {
        unk28 = false;
    }
    if (unk28 && unk1C->CreateDevice(&DAT_00b47e54, &mouse, 0) < 0) {
        unk28 = false;
    }
    if (unk28 && mouse->SetDataFormat(&DAT_00b47c24) < 0) {
        unk28 = false;
    }
    if (unk28) {
        void* hwnd = EclipseGame::Get()->GetWindow()->GetHWND();
        if (mouse->SetCooperativeLevel(hwnd, 6) < 0) {
            unk28 = false;
        }
    }
    if (unk28) {
        dipdw.dwData = 0x400;
        if (mouse->SetProperty((void*)1, &dipdw) < 0) {
            unk28 = false;
        }
    }

    RefreshDeviceStates();
    unsigned int key;
    lastPressTime[key = 0xc] = 0;
    lastPressTime[key = 0xd] = 0;
    lastPressTime[key = 0xe] = 0;
    lastPressTime[key = 0xf] = 0;
    lastPressTime[key = 0x10] = 0;
    lastPressTime[key = 0x11] = 0;
    lastPressTime[key = 0x12] = 0;
    lastPressTime[key = 0x13] = 0;
    lastPressTime[key = 0] = 0;
    lastPressTime[key = 4] = 0;
    lastPressTime[key = 8] = 0;
}

