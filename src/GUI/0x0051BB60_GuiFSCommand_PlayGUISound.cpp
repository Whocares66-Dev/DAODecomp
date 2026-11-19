namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t c, unsigned off);
    wstring substr(unsigned off, unsigned count) const;
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};
}

class GuiFSCommand {
public:
    static void PlayGUISound(int unused, const char* text);
};

// FUNCTION: 0x0051BB60
void GuiFSCommand::PlayGUISound(int unused, const char* text)
{
    std::wstring full(text);
    unsigned pos = full.find(0x20, 0);
    std::wstring name = full.substr(0, pos);
    int row = ((ScriptBackend*)&name)->ForScript_StringToInt();
    std::wstring column = full.substr(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->PlayGUISound(row, &column);
}
