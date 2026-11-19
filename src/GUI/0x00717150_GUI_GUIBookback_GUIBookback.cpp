namespace SmartData {
template <class T> class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int unk[4];
};
}

namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); int a; };
class BaseB { public: virtual void OnNotify(void* attribute); int b[4]; };
class BaseC { public: virtual void fc(); };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void OnNotify(void* attribute);
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
};
}

// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback()
{
}
