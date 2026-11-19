namespace SmartData {
template <class T> class Attribute {
public:
    Attribute(const Attribute& other);
    int unk[4];
};
}

namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); int a; };
class BaseB { public: virtual void OnNotified(void* attribute); int b[4]; };
class BaseC { public: virtual void fc(); };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotified(void* attribute);
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
};
}

// FUNCTION: 0x00717240
GUI::GUIBookback::GUIBookback(const GUIBookback& other)
    : GUI::GUIScene(other), attr0C0(other.attr0C0), attr0D0(other.attr0D0)
{
}
