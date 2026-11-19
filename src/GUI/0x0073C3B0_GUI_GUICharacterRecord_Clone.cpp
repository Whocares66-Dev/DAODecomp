// Candidate for 0x0073C3B0 GUI::GUICharacterRecord::Clone.

namespace GUI {

class GUICharacterRecord {
public:
    GUICharacterRecord(void* src);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUICharacterRecord();
    virtual void OnShow();
    virtual void Close();
    char pad0[0xd4 - 4];
};

}

// FUNCTION: 0x0073C3B0
void* GUI::GUICharacterRecord::Clone()
{
    return new GUICharacterRecord(this);
}
