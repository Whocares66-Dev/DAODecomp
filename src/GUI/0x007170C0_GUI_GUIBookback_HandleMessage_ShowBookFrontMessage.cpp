class WorldMap;

namespace GUI {
class GUISystem {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30();
    virtual void unk34(int v);
};
}

class WorldMap {
public:
    int GetTravelState();
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::GUISystem* guiSystem;
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIBookback {
public:
    bool HandleMessage_ShowBookFrontMessage(void* message);
};
}

// FUNCTION: 0x007170C0
bool GUI::GUIBookback::HandleMessage_ShowBookFrontMessage(void* message)
{
    WorldMap* worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap) {
        if (worldMap->GetTravelState() == 2)
            return true;
    }
    g_clientExoApp->guiSystem->unk34(0x3c);
    return true;
}
