#include "ECInput/Event.h"

// Candidate for 0x0087FCF0 ECInput::RawInputWin32::PollKeyboard.

void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace std {
template<class T> struct vector {
    void push_back(const void* value);
};
}

struct Entry20 { int a[5]; };

struct InputWord {
    unsigned int* SetKeyboard(const unsigned int* code);
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
    unsigned int value;
};

namespace ECInput {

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
    virtual int __stdcall GetDeviceData(unsigned cbObjectData, void* rgdod, unsigned* pdwInOut, unsigned flags);
};

class RawInputWin32 {
public:
    void PollKeyboard(std::vector<void*>* param_1);
    unsigned int GetModifierMask();
    bool IsModifierScancode(int* scancode);
    void EmitKeyReleases(unsigned int mask, void* sink);
    void EmitKeyPresses(unsigned int mask, void* sink);
    void ReleaseHeldKeys(void* sink);
    char pad0[0x20];
    IDirectInputDevice8* keyboard;
    IDirectInputDevice8* mouse;
    bool unk28;
    bool skipKeyboardRead;
    bool pendingEventSet;
    struct {
        unsigned int word;
        unsigned int state;
        unsigned int timestamp;
        unsigned int sequence;
    } pendingEvent;
    char pad1[0x3d - 0x3c];
    unsigned char keyboardState[0x100];
};

}

// FUNCTION: 0x0087FCF0
void ECInput::RawInputWin32::PollKeyboard(std::vector<void*>* param_1)
{
    bool flag = false;
    unsigned int count = 0xffffffff;
    if (pendingEventSet) {
        param_1->push_back(&pendingEvent);
        pendingEventSet = false;
    }
    if (keyboard != 0 && unk28) {
        int hr = keyboard->GetDeviceData(0x14, 0, &count, 1);
        if (hr >= 0) {
            if (count > 0) {
                Entry20* p = new Entry20[count];
                
                hr = keyboard->GetDeviceData(0x14, p, &count, 0);
                unsigned int* scanBase = (unsigned int*)p;

                if (hr >= 0 && !skipKeyboardRead) {
                    flag = true;
                    unsigned int mask = GetModifierMask();
                    unsigned int i = 0;
                    if (count > 0) {
                    unsigned char* state = keyboardState;
                    unsigned int* scan = scanBase;
                    do {
                        if (!IsModifierScancode((int*)scan)) {
                            if ((scan[1] & 0x80) != 0) {
                                unsigned int index = scan[0];
                                InputWord st;
                                unsigned int code;
                                state[index] = 0x80;
                                code = 0x20000;
                                st.SetKeyboard(&code);
                                unsigned int word0 = scan[0];
                                InputWord kw;
                                param_1->push_back(&ECInput::Event(kw.MakeKeyboard(&word0, &mask), &st.value, scan[2], scan[3]));
                            } else {
                                state[scan[0]] = 0;
                                unsigned int word0 = scan[0];
                                InputWord st;
                                unsigned int code = 0x10000;
                                InputWord kw;
                                param_1->push_back(&ECInput::Event(kw.MakeKeyboard(&word0, &mask), st.SetKeyboard(&code), scan[2], scan[3]));
                            }
                        } else {
                            if (scan[1] & 0x80) state[scan[0]] = 0x80;
                            else state[scan[0]] = 0;
                            unsigned int m = GetModifierMask();
                            EmitKeyReleases(mask, param_1);
                            EmitKeyPresses(m, param_1);
                            mask = m;
                        }
                        ++i;
                        scan += 5;
                    } while (i < count);
                    }
                }
                if (p != 0) {
                    delete[] p;
                }
            } else {
                flag = true;
            }
            skipKeyboardRead = false;
            if (flag) {
                return;
            }
        }
        ReleaseHeldKeys(param_1);
        if (hr == (int)0x8007000c || hr == (int)0x8007001e) {
            keyboard->Acquire();
        }
    }
}
