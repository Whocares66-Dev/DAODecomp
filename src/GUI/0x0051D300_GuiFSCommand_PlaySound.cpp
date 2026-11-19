namespace std {
class wstring {
public:
    wstring(const char* text);
    wstring(const wchar_t* text);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    unsigned size;
    unsigned capacity;
};
}

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlaySound(const std::wstring& eventName);
};
}

class GuiFSCommand {
public:
    static void PlaySound(int unused, const char* name);
};

// FUNCTION: 0x0051D300
void GuiFSCommand::PlaySound(int unused, const char* name)
{
    std::wstring local(name);
    const wchar_t* p = local.storage.ptr;
    if (local.capacity < 8) {
        p = local.storage.buf;
    }
    GUI::GUIManager::Get()->PlaySound(p);
}
