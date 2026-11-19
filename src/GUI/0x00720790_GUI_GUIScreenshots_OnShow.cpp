namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
class ResMan {
public:
    void AddSource(std::wstring* name, bool flag, int id, int a, void* p, int b, int c);
};
ResMan* Manager();
}

namespace SmartData {
class RefreshHolder {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void RefreshData();
};
}

namespace GUI {
class GUIScene {
public:
    void OnShow();
    int pad0[7];   // 0x00..0x1B
};

class GUIScreenshots : public GUI::GUIScene {
public:
    void OnShow();
    SmartData::RefreshHolder holder;   // 0x1C
};
}

// FUNCTION: 0x00720790
void GUI::GUIScreenshots::OnShow()
{
    {
        std::wstring name(L"SCREENSHOTS:");
        ECResMan::Manager()->AddSource(&name, false, 0x186a5, 0, 0, 0, 0);
    }
    holder.RefreshData();
    GUIScene::OnShow();
}
