#include <windows.h>
#include "ECInput/Event.h"
#include "ECInput/IRawInput.h"

struct DIDEVICEOBJECTDATA {
    unsigned int dwOfs;
    unsigned int dwData;
    unsigned int dwTimeStamp;
    unsigned int dwSequence;
    unsigned int dwAppData;
};

class IDirectInputDevice8 {
public:
    virtual int __stdcall QueryInterface(void*, void**);
    virtual unsigned __stdcall AddRef();
    virtual unsigned __stdcall Release();
    virtual int __stdcall GetCapabilities(void*);
    virtual int __stdcall EnumObjects(void*, void*, unsigned);
    virtual int __stdcall GetProperty(void*, void*);
    virtual int __stdcall SetProperty(void*, void*);
    virtual int __stdcall Acquire();
    virtual int __stdcall Unacquire();
    virtual int __stdcall GetDeviceState(unsigned, void*);
    virtual int __stdcall GetDeviceData(unsigned, DIDEVICEOBJECTDATA*, unsigned*, unsigned);
};

class InputWord {
public:
    InputWord() {}
    unsigned int value;
    unsigned int* MakeMouse(const unsigned int& code, const unsigned int& modifiers);
    unsigned int* MakeAxis(const unsigned int& code);
    unsigned int* SetMouse(const unsigned int& state);
};

namespace std {
template<class T> class vector {
public:
    void push_back(const T&);
};

template<class K, class V> class map {
public:
    V& operator[](const K&);
    char data[20];
};
}

class Stub {
public:
    bool GetByte_0xC();
};

struct CClientOptions {
    char pad0[0x350];
    Stub swapMouseButtons;
};
extern CClientOptions* g_ClientOptions;

namespace ECInput {
class RawInputWin32 : public IRawInput {
public:
    int cursorX, cursorY, unkC, unk10;
    int mouseX, mouseY;
    char pad1C[8];
    IDirectInputDevice8* mouse;
    bool unk28;
    char pad29[0x160 - 0x29];
    std::map<unsigned int, int> lastPressTime;
    unsigned int unk174;
    bool cursorInside;

    unsigned int GetModifierMask();
    void EmitMouseButtonReleases(unsigned int, std::vector<Event>*);
    void EmitMouseButtonPresses(unsigned int, std::vector<Event>*);
    void ReleaseHeldMouseButtons(std::vector<Event>*);
    void ReadMouse(std::vector<Event>*);
};
}

using namespace ECInput;

__forceinline void AppendEvent(std::vector<Event>* events, const Event& event)
{
    events->push_back(event);
}

// FUNCTION: 0x0087FF40
void RawInputWin32::ReadMouse(std::vector<Event>* events)
{
    unsigned count = -1;
    unsigned modifiers = GetModifierMask();

    if (cursorX != unkC) {
        AppendEvent(events, Event(InputWord().MakeAxis(0), InputWord().MakeAxis(0x10000), 0, 0));
    }
    if (cursorY != unk10) {
        AppendEvent(events, Event(InputWord().MakeAxis(1), InputWord().MakeAxis(0x10000), 0, 0));
    }
    unkC = cursorX;
    unk10 = cursorY;

    if (!cursorInside) {
        count = -1;
        mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 0);
        return;
    }
    if (mouse && unk28) {
        if (modifiers != unk174) {
            EmitMouseButtonReleases(unk174, events);
            EmitMouseButtonPresses(modifiers, events);
        }
        unk174 = modifiers;
        count = -1;
        HRESULT hr = mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 1);
        if (hr >= 0) {
            if (count > 0) {
                DIDEVICEOBJECTDATA* data = new DIDEVICEOBJECTDATA[count];
                if (mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), data, &count, 0) >= 0) {
                    bool sawX = false, sawY = false;
                    unsigned i = 0;
                    for (; i < count; ++i) {
                        DIDEVICEOBJECTDATA& record = data[i];
                        if (record.dwOfs == 0) {
                            mouseX += record.dwData;
                            sawX = true;
                        } else if (record.dwOfs == 4) {
                            mouseY += record.dwData;
                            sawY = true;
                        } else if (record.dwOfs == 8) {
                            int clicks = static_cast<int>(record.dwData) / WHEEL_DELTA;
                            if (clicks > 0) {
                                for (int click = 0; click < clicks; ++click) {
                                    AppendEvent(events, Event(InputWord().MakeMouse(22, 0),
                                        InputWord().SetMouse(0x50000), record.dwTimeStamp, record.dwSequence));
                                }
                            } else {
                                clicks = -clicks;
                                for (int click = 0; click < clicks; ++click) {
                                    AppendEvent(events, Event(InputWord().MakeMouse(23, 0),
                                        InputWord().SetMouse(0x50000), record.dwTimeStamp, record.dwSequence));
                                }
                            }
                        } else {
                            unsigned buttonCode = record.dwOfs;
                            if (g_ClientOptions->swapMouseButtons.GetByte_0xC()) {
                                if (buttonCode == 12)
                                    buttonCode = 13;
                                else if (buttonCode == 13)
                                    buttonCode = 12;
                            }
                            if (record.dwData & 0x80) {
                                unsigned timestamp = record.dwTimeStamp;
                                if (timestamp - lastPressTime[record.dwOfs] < 200) {
                                    lastPressTime[record.dwOfs] = 0;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                        InputWord().SetMouse(0x30000), record.dwTimeStamp, record.dwSequence));
                                } else {
                                    lastPressTime[record.dwOfs] = timestamp;
                                    AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                        InputWord().SetMouse(0x20000), record.dwTimeStamp, record.dwSequence));
                                }
                            } else {
                                AppendEvent(events, Event(InputWord().MakeMouse(buttonCode, modifiers),
                                    InputWord().SetMouse(0x10000), record.dwTimeStamp, record.dwSequence));
                            }
                        }
                    }
                    // The executable uses the index just past the last returned record here.
                    if (sawX) {
                        AppendEvent(events, Event(InputWord().MakeMouse(20, 0), InputWord().SetMouse(0x40000),
                                                  data[i].dwTimeStamp, data[i].dwSequence));
                    }
                    if (sawY) {
                        AppendEvent(events, Event(InputWord().MakeMouse(21, 0), InputWord().SetMouse(0x40000),
                                                  data[i].dwTimeStamp, data[i].dwSequence));
                    }
                }
                if (data)
                    delete[] data;
            }
        } else {
            ReleaseHeldMouseButtons(events);
            if ((hr == (HRESULT)0x8007000c || hr == (HRESULT)0x8007001e) && mouse->Acquire() == 0) {
                count = -1;
                mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &count, 0);
            }
        }
    }
}
