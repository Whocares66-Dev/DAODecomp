#include <windows.h>

namespace std {
struct wstring {
    int unk0;
};
template <class T> struct vector {
    void push_back(const T& v);
};
}

class SoundManager {
public:
    static SoundManager* Get();
    bool LoadProject(const std::wstring* name, bool precache);
};

class CutscenePlayer {
public:
    char pad0[0x1a0];
    std::vector<std::wstring> soundProjects;

    bool LoadSoundProject(const std::wstring& project);
};

// FUNCTION: 0x007D8140
bool CutscenePlayer::LoadSoundProject(const std::wstring& project)
{
    if (SoundManager::Get()->LoadProject(&project, false)) {
        soundProjects.push_back(project);
        return true;
    }
    return false;
}
