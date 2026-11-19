namespace GUI {
class GUIScene {
public:
    char pad0[0x58];
};

class GUILoading : public GUI::GUIScene {
public:
    GUILoading(const GUILoading& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUILoading();
    virtual void OnShow();
    virtual void Close();
    char pad1[0xf0 - 0x58];
};
}

// FUNCTION: 0x00728850
void* GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}
