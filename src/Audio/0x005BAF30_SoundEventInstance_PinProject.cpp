namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
    int FUN_004C1090(const wchar_t* s, unsigned pos);
};
}

extern const wchar_t DAT_00aebf7c[];

namespace ECBase {
class ECString {
public:
    std::wstring Left(int count);
};
}

class SoundManager {
public:
    static SoundManager* Get();
    bool LoadProject(void* name, bool precache);
};

class SoundEventInstance {
public:
    char pad0[0x38];
    std::wstring projectName;
    std::wstring reverbPreset;
    char pad1[0xbc - 0x70];
    unsigned char holdsProject;
    char pad2;
    unsigned char ownedByManager;

    bool GetEventPath(std::wstring* outName);
    void PinProject(bool pin);
};

// FUNCTION: 0x005BAF30
void SoundEventInstance::PinProject(bool pin)
{
    if (ownedByManager == 0 && holdsProject == 0 && pin) {
        std::wstring path;
        if (GetEventPath(&path)) {
            int n = path.FUN_004C1090(DAT_00aebf7c, 0);
            if (n >= 0)
                projectName = ((ECBase::ECString*)&path)->Left(n);
            holdsProject = SoundManager::Get()->LoadProject(&projectName, false);
        }
    }
    ownedByManager = 1;
}
