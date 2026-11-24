#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);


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
    std::wstring name;
    GroupedInputs* GetAction(std::wstring key);
    bool HandleMessage_EnableKeyRemappingMessage(void* msg);
};
}
}

class InputMapper {
public:
    int pad0[0x17];
    unsigned char unk5C;
    static InputMapper* Get();
};

struct KeyRemapMessage {
    int pad0;
    std::wstring text;
    int kind;
};

// FUNCTION: 0x008947F0
bool Eclipse::GroupedInputMappings::GroupedInputMappings::HandleMessage_EnableKeyRemappingMessage(void* msg)
{
    KeyRemapMessage* m = (KeyRemapMessage*)msg;
    InputMapper::Get()->unk5C = 1;
    name = m->text;
    if (m->kind == 0) {
        Eclipse::GroupedInputMappings::GroupedInputs* a = GetAction(std::wstring(name));
        a->field58.vslot21(1);
        return true;
    }
    if (m->kind == 1) {
        Eclipse::GroupedInputMappings::GroupedInputs* b = GetAction(std::wstring(name));
        b->field68.vslot21(1);
        return true;
    }
    return true;
}
