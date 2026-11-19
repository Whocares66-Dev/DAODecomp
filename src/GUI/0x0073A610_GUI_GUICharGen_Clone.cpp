// Candidate for 0x0073A610 GUI::GUICharGen::Clone.

void* operator_new(unsigned int size);

namespace GUI {

class GUIPaperdoll {
public:
    void UpdateCharacterPortrait();
};

class GUICharGen {
public:
    GUICharGen(const GUICharGen& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICharGen();
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    int pad114[0x3C / 4];
    bool HandleMessage_CharGenUploadInfoMessage(void* msg);
};

}

// FUNCTION: 0x0073A610
void* GUI::GUICharGen::Clone()
{
    return new GUICharGen(*this);
}
