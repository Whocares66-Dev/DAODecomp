namespace std {
struct wstring {
    char pad[0x1c];
    wstring(const char* text);
    ~wstring();
};
}

namespace GUI {
struct ScaleformManager {
    void SetKeyboardFilter(std::wstring* field);
};
}

struct EclipseGame {
    static EclipseGame* Get();
};

struct KeyInput {
    int pad0[2];
    const char* name;
};

extern GUI::ScaleformManager* g_scaleformManager;

struct NameHolder {
    std::wstring s;
    NameHolder(const char* n) : s(n) {}
};

class GuiExternal {
public:
    static void FilterKeyboardInput(int unused, KeyInput* input, int flag);
};

// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(int unused, KeyInput* input, int flag)
{
    if (flag == 1) {
        if (EclipseGame::Get() != 0) {
            NameHolder h(input->name);
            g_scaleformManager->SetKeyboardFilter(&h.s);
        }
    }
}
