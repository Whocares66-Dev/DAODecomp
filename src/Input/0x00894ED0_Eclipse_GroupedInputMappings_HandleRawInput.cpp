#include "DisableKeyRemappingMessage.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad0[7];
    wstring(const wstring& source);
    ~wstring() {}
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool FUN_004C0E80(const wchar_t* s);
    void Assign(const wchar_t* s);
};
}

extern wchar_t DAT_00adef14[];

namespace Messages {

}



class Stub {
public:
    unsigned char GetByte_0xC();
};

class InputWord {
public:
    InputWord() {}
    unsigned int value;
    unsigned int* StripModifiers(unsigned int* out) const;
    unsigned int* MakeMouse(const unsigned int& code, const unsigned int& mods);
    unsigned int* MakeKeyboard(const unsigned int& code, const unsigned int& mods);
};

namespace Eclipse {
namespace GroupedInputMappings {
class ActionBase {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21(int arg);
};

class GroupedInputs {
public:
    int pad0[0x16];
    ActionBase field58;
    int pad1[0x3];
    ActionBase field68;
};

class GroupedInputMappings {
public:
    int pad0[0x2f];
    ECBase::ECString name;
    GroupedInputs* GetAction(std::wstring key);
    bool HandleMessage_DisableKeyRemappingMessage(void* msg);
    bool SetKey(const std::wstring& key, unsigned int* word, int a, bool b);
    bool HandleRawInput(unsigned int param);
};
}
}

// FUNCTION: 0x00894ED0
bool Eclipse::GroupedInputMappings::GroupedInputMappings::HandleRawInput(unsigned int param)
{
    if (name.FUN_004C0E80(DAT_00adef14)) {
        InputWord local_1c;
        local_1c.value = *(unsigned int*)(param + 4);
        local_1c.StripModifiers(&param);

        if (param != *InputWord().MakeMouse(0xd, 0)) {
            if (param != *InputWord().MakeMouse(0xc, 0)) {
                if (param != *InputWord().MakeKeyboard(0xdb, 0)) {
                    if (param != *InputWord().MakeKeyboard(0xdc, 0)) {
                        if (param != *InputWord().MakeKeyboard(0xdd, 0)) {
                            if (SetKey(name, &local_1c.value, ((Stub*)&GetAction(std::wstring(name))->field58)->GetByte_0xC() == 0, true)) {
                                DisableKeyRemappingMessage msg;
                                HandleMessage_DisableKeyRemappingMessage(&msg);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}







