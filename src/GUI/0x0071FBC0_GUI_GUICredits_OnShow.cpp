namespace std {
struct wstring {
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    int mysize;
    int myres;
    int pad;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wchar_t* s, unsigned n);
    ~wstring();
    void operator=(const wstring& s);
    wstring* assign(const wchar_t* s, unsigned n);
};
}

struct Stub {
    int unk0;
    void* GetAddress_0xC();
};

struct Resources {
    void* resource;
    static Resources Find(void* key, int id);
    void* Data();
    int Size();
    ~Resources();
};

class MusicController {
public:
    void StartCreditsMusic();
};

class SoundManager {
public:
    static void* Get();
    char pad0[0x120];
    MusicController* musicController;
};

class CClientOptions {
public:
    char pad0[0x118];
    Stub s118;
};

extern CClientOptions* g_ClientOptions;
extern int g_resourceType;

namespace GUI {
class GUIScene {
public:
    char pad0[0xc0];
    void OnShow();
};

class GUICredits : public GUIScene {
public:
    void OnShow();
    unsigned CountNewlines(std::wstring* text);
};
}

// FUNCTION: 0x0071FBC0
void GUI::GUICredits::OnShow()
{
    std::wstring text(L"");
    if (g_ClientOptions != 0) {
        text.operator=(*(std::wstring*)g_ClientOptions->s118.GetAddress_0xC());
    }
    Resources res = Resources::Find((char*)this + 0xf8, g_resourceType);
    if (res.resource != 0) {
        unsigned short* data;
        std::wstring line;
        data = (unsigned short*)res.Data();
        unsigned size = (unsigned)res.Size();
        if (size > 2 && data != 0 && *data == 0xfeff) {
            size -= 2;
            size >>= 1;
            data += 1;
            line.operator=(std::wstring((const wchar_t*)data, size));
        }
        unsigned n = CountNewlines(&line);
        *(unsigned*)((Stub*)((char*)this + 0xe8))->GetAddress_0xC() = n;
        ((std::wstring*)((Stub*)((char*)this + 0xc0))->GetAddress_0xC())->operator=(line);
    }
    SoundManager* sm = (SoundManager*)SoundManager::Get();
    if (sm->musicController != 0) {
        ((SoundManager*)SoundManager::Get())->musicController->StartCreditsMusic();
    }
    GUIScene::OnShow();
}
