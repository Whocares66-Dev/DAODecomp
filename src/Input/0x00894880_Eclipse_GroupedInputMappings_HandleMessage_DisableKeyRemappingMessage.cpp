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
    void Assign(const wchar_t* s);
};
}

extern wchar_t DAT_00adef14[];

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
};
}
}

class InputMapper {
public:
    int pad0[0x17];
    unsigned char unk5C;
    static InputMapper* Get();
};

// FUNCTION: 0x00894880
bool Eclipse::GroupedInputMappings::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage(void* msg)
{
    Eclipse::GroupedInputMappings::GroupedInputs* a = GetAction(std::wstring(name));
    a->field58.vslot21(0);
    Eclipse::GroupedInputMappings::GroupedInputs* b = GetAction(std::wstring(name));
    b->field68.vslot21(0);
    InputMapper::Get()->unk5C = 0;
    name.Assign(DAT_00adef14);
    return true;
}
