namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t c, unsigned pos) const;
    wstring substr(unsigned pos, unsigned count) const;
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
    void StopGUISound(int row, std::wstring* column);
};
}

class GuiFSCommand {
public:
    static void StopGUISound(int unused, const char* text);
};

// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(int unused, const char* text)
{
    std::wstring str(text);
    unsigned pos = str.find(0x20, 0);
    std::wstring first = str.substr(0, pos);
    int row = ((ScriptBackend*)&first)->ForScript_StringToInt();
    std::wstring column = str.substr(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, &column);
}
