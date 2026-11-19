// Candidate for 0x0087DDC0 ECInput::RawInputWin32::RefreshDeviceStates.

namespace ECInput {

// IDirectInputDevice8 (COM): __stdcall virtuals, this pushed as the first stack argument.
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
};

class RawInputWin32 {
public:
    void RefreshDeviceStates();
    char pad0[0x20];
    IDirectInputDevice8* keyboard;
    IDirectInputDevice8* mouse;
    char pad1[0x3c - 0x28];
    bool keyboardOk;
    unsigned char keyboardState[0x100];
    char pad2[0x179 - 0x13d];
    bool mouseOk;
    char pad3[2];
    unsigned char mouseState[0x14];
};

}

// FUNCTION: 0x0087DDC0
void ECInput::RawInputWin32::RefreshDeviceStates()
{
    int hr = keyboard->GetDeviceState(0x100, keyboardState);
    bool ok = hr >= 0;
    keyboardOk = ok;
    if (!ok && (hr == (int)0x8007000c || hr == (int)0x8007001e)) {
        keyboard->Acquire();
    }
    hr = mouse->GetDeviceState(0x14, mouseState);
    ok = hr >= 0;
    mouseOk = ok;
    if (!ok && (hr == (int)0x8007000c || hr == (int)0x8007001e)) {
        mouse->Acquire();
    }
}
