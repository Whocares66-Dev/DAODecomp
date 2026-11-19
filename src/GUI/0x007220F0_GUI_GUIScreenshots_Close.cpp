// Candidate for 0x007220F0 GUI::GUIScreenshots::Close.

namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ECResMan {
public:
    class ResMan {
    public:
        void ReleaseSource();
    };
    static ResMan* __stdcall Manager(const std::wstring& name);
};

namespace GUI {

class GUIScene {
public:
    void Close();
};

class GUIScreenshots : public GUIScene {
public:
    void SaveChangedDescriptions();
    void ClearLists();
    void Close();
};

}

// FUNCTION: 0x007220F0
void GUI::GUIScreenshots::Close()
{
    SaveChangedDescriptions();
    ClearLists();
    GUIScene::Close();
    std::wstring s(L"SCREENSHOTS:");
    ECResMan::Manager(s)->ReleaseSource();
}
