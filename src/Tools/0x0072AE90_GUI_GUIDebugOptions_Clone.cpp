// Candidate for 0x0072AE90 GUI::GUIDebugOptions::Clone.

namespace GUI {
class GUIDebugOptions {
public:
    GUIDebugOptions(const GUIDebugOptions& other);
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIDebugOptions();
    virtual void OnShow();
    virtual void Close();

    char pad0[0x188 - 0x04];
};
}

// FUNCTION: 0x0072AE90
void* GUI::GUIDebugOptions::Clone()
{
    return new GUIDebugOptions(*this);
}
