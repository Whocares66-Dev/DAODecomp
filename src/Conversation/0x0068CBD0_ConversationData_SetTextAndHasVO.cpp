// Candidate for 0x0068CBD0 ConversationData::SetTextAndHasVO.

namespace SmartData {
class StringAttribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetValue(void* value);
    int pad[9];
};

class BoolAttribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetValue(int value);
};
}

class ConversationData {
public:
    int pad0[0x16];                          // +0x00 .. +0x57
    SmartData::StringAttribute npcLine;      // +0x58
    int pad1[(0xD4 - 0x58 - 0x28) / 4];      // +0x80 .. +0xD3
    SmartData::BoolAttribute hasVO;          // +0xD4
    void SetTextAndHasVO(void* text, int hasVO);
};

// FUNCTION: 0x0068CBD0
void ConversationData::SetTextAndHasVO(void* text, int value)
{
    npcLine.SetValue(text);
    hasVO.SetValue(value);
}
