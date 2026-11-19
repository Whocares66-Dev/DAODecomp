namespace SmartData {
class AttributeBool {
public:
    virtual void unk_vt00();
    virtual void unk_vt01();
    virtual void unk_vt02();
    virtual void unk_vt03();
    virtual void unk_vt04();
    virtual void unk_vt05();
    virtual void unk_vt06();
    virtual void unk_vt07();
    virtual void unk_vt08();
    virtual void unk_vt09();
    virtual void unk_vt10();
    virtual void unk_vt11();
    virtual void unk_vt12();
    virtual void unk_vt13();
    virtual void unk_vt14();
    virtual void unk_vt15();
    virtual void unk_vt16();
    virtual void unk_vt17();
    virtual void unk_vt18();
    virtual void unk_vt19();
    virtual void unk_vt20();
    virtual void SetValue(bool v);
};
}

namespace GUI {
class GUIBookback {
public:
    void SetShowBlack(bool show);
    int pad0[0x34];
    SmartData::AttributeBool attr0D0;
};
}

// FUNCTION: 0x00716A00
void GUI::GUIBookback::SetShowBlack(bool show)
{
    attr0D0.SetValue(show);
}
