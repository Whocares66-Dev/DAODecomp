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
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad0C4[7];    // rest of object, up to 0xE0 total
};
}

// FUNCTION: 0x007174A0
void* GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}
