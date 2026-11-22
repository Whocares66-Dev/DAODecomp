#pragma once
#include <windows.h>
#include "Input/StateAnswer.h"

namespace ECMemory { void operator_delete(void* p); }
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    void _Tidy(bool wipe);
    ~vector() throw() { _Tidy(); }
    void reserve(unsigned int count);
    void FUN_0087EA20(unsigned int count);
    void push_back(const T& value);
    void push_back(const T* value);
    int unk0;
    T* first;
    T* last;
    T* end;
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
    ~map() {
        erase(Begin(), End());
        ECMemory::operator_delete(head);
        head = 0;
        size = 0;
    }
    int unk0;
    Node* head;
    int size;
    int unkC;
    int unk10;
    __declspec(noalias) V& operator[](const K& key);
};
}
class InputWord {
public:
    __forceinline InputWord() {}
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
    unsigned int* SetKeyboard(const unsigned int* code);
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
    unsigned int* SetMouse(const unsigned int* code);
    unsigned int* MakeAxis(unsigned int* code);
    unsigned int* MakeMouse(const unsigned int& code, const unsigned int& mods);
    unsigned int* SetMouse(const unsigned int& code);
    unsigned int* MakeAxis(const unsigned int& code);
    int GetCode();
    unsigned int GetModifiers() const;
    union { unsigned int value; unsigned int word; };
};
namespace InputMapper { class KeyWord { public: int unk0, unk4; KeyWord(const unsigned int*, const unsigned int*); }; }
namespace ECInput {
struct Event {
    InputMapper::KeyWord key;
    unsigned int timestamp, sequence;
    Event();
    Event(unsigned int* word, unsigned int* state, unsigned int timestamp, unsigned int sequence);
};
class IRawInput {
public:
    virtual ~IRawInput() {}
    virtual void Poll(void* sink) = 0;
    virtual void GetInputState(unsigned int* word, void* out) = 0;
    virtual bool Acquire() { return true; }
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
    void SetPendingEvent(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    void RefreshDeviceStates();
    __declspec(noinline) bool IsScancodeDown(int* scancode);
    void QueryAxisState(unsigned int* word, Input::StateAnswer* answer);
    void SetHeldCursorPoint(void* point);
    int IsModifierScancode(int* scancode);
    unsigned int GetModifierMask();
    bool IsKeyDown(unsigned int* word);
    void IsKeyDownWithModifiers(unsigned int* word, Input::StateAnswer* answer);
    void QueryMouseState(unsigned int* word, void* out);
    void AddTypedCharacter(unsigned short character);
    void QueueEvent(unsigned int word, unsigned int state, unsigned int timestamp, unsigned int sequence);
    void ClearTypedInput();
    void ReleaseHeldKeys(void* sink);
    void ReleaseHeldMouseButtons(std::vector<Event>* events);
    void EmitKeyReleases(unsigned int mask, void* sink);
    void EmitKeyPresses(unsigned int mask, void* sink);
    void EmitMouseButtonReleases(unsigned int mask, std::vector<Event>* events);
    void EmitMouseButtonPresses(unsigned int mask, std::vector<Event>* events);
    void PollKeyboard(std::vector<Event>* events);
    void ReadMouse(std::vector<Event>* events);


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
    union {
        unsigned char mouseState[0x14];
        struct { int mouseStateX, mouseStateY, mouseStateZ; unsigned char mouseButtons[8]; };
    };
};

}

