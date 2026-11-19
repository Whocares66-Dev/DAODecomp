// Candidate for 0x00727C10 GUI::GUICrafting::Clone.

namespace GUI {
class GUICrafting {
public:
    GUICrafting(const GUICrafting& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICrafting();
    virtual void OnShow();
    virtual void Close();

    char pad0[0xec - 0x04];
};
}

// FUNCTION: 0x00727C10
void* GUI::GUICrafting::Clone()
{
    return new GUICrafting(*this);
}
