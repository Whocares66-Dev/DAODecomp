namespace SmartData {
template <class T> class Attribute {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C(); virtual void unk50();
    virtual void SetValue(T value);
    int unk[4];
};
}

namespace GUI {
class GUIScene {
public:
    void OnShow();
    int pad0[0x2F];   // 0x00..0xBB
    bool shown;       // 0xBC
};

class GUIBookback : public GUI::GUIScene {
public:
    void OnShow();
    SmartData::Attribute<bool> attr0C0;
};
}

// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown) {
        GUIScene::OnShow();
        attr0C0.SetValue(false);
    }
}
