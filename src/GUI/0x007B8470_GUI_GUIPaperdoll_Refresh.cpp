// Candidate for 0x007B8470 GUI::GUIPaperdoll::Refresh. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
    char pad[0x10];
};
}

namespace std { class wstring; }
class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    char pad0[0x7b4];
    bool modelBuildAllowed;
};

namespace GUI {
class CharGenMorphConfig {
public:
    static void* __cdecl Get();
};
}

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged() = 0;
};

namespace GUI {

class GUIPaperdoll {
public:
    class Command {
    public:
        Command() : unk04(false) {}
        virtual ~Command() {}
        virtual void Execute();
        virtual void Finish();
        bool unk04;
    };

    class CommandCreateMorph : public Command {
    public:
        CommandCreateMorph(int req, void* src, void* pd) {
            request = req;
            pad0C = 0;
            pad10 = 0;
            source = src;
            paperdoll = pd;
        }
        virtual ~CommandCreateMorph();
        virtual void Execute();
        virtual void Finish();
        int request;
        int pad0C;
        int pad10;
        void* source;
        void* paperdoll;
    };

    class CAppearance {
    public:
        CAppearance();
        ~CAppearance();
        int pad[0x1F0 / 4];
    };

    class CommandCreateCreature : public Command {
    public:
        CommandCreateCreature(int request, void* source, void* paperdoll, bool flagA, bool flagB);
        virtual ~CommandCreateCreature();
        virtual void Execute();
        virtual void Finish();
    private:
        int request;
        int pad0C;
        CAppearance appearance;
        void* unk200;
        void* source;
        void* paperdoll;
        bool flagA;
        bool flagB;
    };

    char pad0[0x58];
    void* field58;
    char pad1[0x298 - 0x5c];
    float field298;
    char pad2[0x2d0 - 0x29c];
    IPaperdollLister* lister2d0;
    char pad4[0x2dc - 0x2d4];
    std::vector<Command*> commands2dc;
    char pad5[4];
    int field2F0;
    void ResetMorphEditor();
    int GetHeroRaceGenderIndex();
    void LoadHeadPresetByName(void* name);
    void ReadSlidersFromRecipe();
    void KeepNonSliderTargets();
    void Refresh(void* hero, bool loadPreset, bool noPoseSync);
};

}

// FUNCTION: 0x007B8470
void GUI::GUIPaperdoll::Refresh(void* hero, bool loadPreset, bool noPoseSync)
{
    void* source = hero;
    field2F0++;
    field58 = hero;
    if (hero != 0) {
        if (g_clientExoApp->gameModeController->GetGameMode() == 0xb) {
            ((CCCreature*)source)->modelBuildAllowed = false;
        }
        if (loadPreset) {
            ResetMorphEditor();
            field298 = 0.0f;
            int race = GetHeroRaceGenderIndex();
            void* cfg = CharGenMorphConfig::Get();
            Core* presets = (Core*)((char*)cfg + (race + 1) * 16);
            void* name = presets->VectorAtOrEmpty<std::wstring>((unsigned int)field298);
            LoadHeadPresetByName(name);
            ReadSlidersFromRecipe();
            KeepNonSliderTargets();
            if (lister2d0 != 0) {
                lister2d0->OnPaperdollChanged();
            }
            commands2dc.push_back(new CommandCreateMorph(field2F0, source, this));
        }
        hero = new CommandCreateCreature(field2F0, source, this, loadPreset, noPoseSync); commands2dc.push_back((Command*)hero);
    }
}


