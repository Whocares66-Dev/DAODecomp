namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class MusicController {
public:
    void EndCreditsMusic();
};

class SoundManager {
public:
    static SoundManager* Get();
    char pad0[0x120];
    MusicController* musicController;
};

namespace GUI {
class GUIScene {
public:
    char pad0[0xc0];
    void Close();
};

class GUICredits : public GUIScene {
public:
    void Close();
};
}

// FUNCTION: 0x0071F620
void GUI::GUICredits::Close()
{
    MusicController* mc = SoundManager::Get()->musicController;
    if (mc != 0) {
        SoundManager::Get()->musicController->EndCreditsMusic();
    }
    GUIScene::Close();
    std::wstring local(L"");
    typedef void (__thiscall *Fn)(void*, std::wstring*);
    void* obj = (char*)this + 0xc0;
    Fn fn = (Fn)((void**)*(void**)obj)[0x54 / 4];
    fn(obj, &local);
}
