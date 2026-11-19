namespace ECMemory {
void operator_delete(void* p);
}

namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const wchar_t* s);
};
}

class MusicThemeWrapper {
public:
    ~MusicThemeWrapper();
};

class MusicController {
public:
    int pad0[7];
    ECBase::ECString themeName;
    ECBase::ECString returnTheme;
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x88 - 0x5C];
    float pendingStateDelay;
    float pendingState;
    char pad2[2];
    unsigned char oneShotTheme;
    void ResetTheme();
};

// FUNCTION: 0x005B7470
void MusicController::ResetTheme()
{
    MusicThemeWrapper* t = this->theme;
    if (t != 0) {
        t->~MusicThemeWrapper();
        ECMemory::operator_delete(t);
        this->theme = 0;
    }
    this->pendingStateDelay = -1.0f;
    this->pendingState = 0.0f;
    this->themeName.Assign(L"");
    this->returnTheme.Assign(L"");
    this->lastMode = -1;
    this->oneShotTheme = 0;
}
