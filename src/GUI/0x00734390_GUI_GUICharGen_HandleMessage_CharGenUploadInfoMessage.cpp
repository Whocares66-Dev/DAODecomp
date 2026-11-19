namespace GUI {

class GUIPaperdoll {
public:
    void UpdateCharacterPortrait();
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_CharGenUploadInfoMessage(void* msg);
};

}

namespace Online {
    void __cdecl UploadCharacterInfo(bool silent);
}

// FUNCTION: 0x00734390
bool GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage(void* msg)
{
    if (paperdoll110 != 0) {
        paperdoll110->UpdateCharacterPortrait();
        Online::UploadCharacterInfo(false);
        return true;
    }
    return false;
}
