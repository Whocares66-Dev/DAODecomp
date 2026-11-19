// Candidate for 0x005239B0 GUI::GUISystem::SetDefaultCursorName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
    class wstring {
    public:
        wstring& operator=(const wstring& other);
    };
}

namespace GUI {
    class GUISystem {
    public:
        int pad0[0x104 / 4];
        std::wstring defaultCursorName;
        void SetDefaultCursorName(const std::wstring& name);
    };
}

// FUNCTION: 0x005239B0
void GUI::GUISystem::SetDefaultCursorName(const std::wstring& name)
{
    defaultCursorName = name;
}
