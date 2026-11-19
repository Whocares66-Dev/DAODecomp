// Candidate for 0x00730440 GUI::GUIItemUpgrade::Close. Check: python tools/daocheck.py <this file>

class UpgradeTarget {
public:
    void FUN_005198D0(char flag);
};

class UpgradeData {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void Release();
    UpgradeTarget* GetAddress_0xC();
};

namespace GUI {
class GUIScene {
public:
    void Close();
};

class GUIItemUpgrade : public GUIScene {
public:
    char pad0[0xc0];
    UpgradeData GUIItemUpgrade_data;
    char pad1[0xdc - 0xc0 - sizeof(UpgradeData)];
    UpgradeData data_dc;
    void Close();
};
}

// FUNCTION: 0x00730440
void GUI::GUIItemUpgrade::Close()
{
    GUIScene::Close();
    GUIItemUpgrade_data.GetAddress_0xC()->FUN_005198D0(0);
    GUIItemUpgrade_data.Release();
    data_dc.GetAddress_0xC()->FUN_005198D0(0);
    data_dc.Release();
}
