#include "DisableKeyRemappingMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

// Isolate the older string and vector declarations bundled with InputWord.
#define std InputWordStd
#define ECBase InputWordECBase
#include "InputWord.h"
#undef ECBase
#undef std

extern wchar_t DAT_00adef14[];

class Stub {
public:
    unsigned char GetByte_0xC();
};

// Keep the output storage uninitialized until MakeMouse or MakeKeyboard fills it.
struct InputWordResult : InputWord {
    InputWordResult() {}
};

__forceinline unsigned int* InputArgument(const unsigned int& value)
{
    return const_cast<unsigned int*>(&value);
}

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

class MappingName : public ECBase::ECString {
public:
    bool FUN_004C0E80(const wchar_t* value);
};

class GroupedInputMappings {
public:
    int pad0[0x2f];
    MappingName name;
    GroupedInputs* GetAction(ECBase::ECString key);
    bool HandleMessage_DisableKeyRemappingMessage(void* msg);
    bool SetKey(const ECBase::ECString& key, unsigned int* word, int a, bool b);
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

        if (param != *InputWordResult().MakeMouse(InputArgument(0xd), InputArgument(0))) {
            if (param != *InputWordResult().MakeMouse(InputArgument(0xc), InputArgument(0))) {
                if (param != *InputWordResult().MakeKeyboard(InputArgument(0xdb), InputArgument(0))) {
                    if (param != *InputWordResult().MakeKeyboard(InputArgument(0xdc), InputArgument(0))) {
                        if (param != *InputWordResult().MakeKeyboard(InputArgument(0xdd), InputArgument(0))) {
                            if (SetKey(name, &local_1c.value, ((Stub*)&GetAction(ECBase::ECString(name))->field58)->GetByte_0xC() == 0, true)) {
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







