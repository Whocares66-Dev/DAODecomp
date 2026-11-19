namespace GUI {
class GUIMap {
public:
    GUIMap(const GUIMap& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIMap();
    virtual void OnShow();
    virtual void Close();
    char pad0[0xc0];
    bool maskActive;
    char pad1[7];
    int holder;
    int pad2[6];
};
}

// FUNCTION: 0x0072F9A0
void* GUI::GUIMap::Clone()
{
    return new GUIMap(*this);
}
