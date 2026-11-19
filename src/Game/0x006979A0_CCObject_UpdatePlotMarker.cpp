namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace SmartData {
class Attribute {
public:
    int pad[4];
    int Get();
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    void ShowFloatyIcon(void* object, void* icon);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CClientOptions {
public:
    char pad0[0xA8];
    SmartData::Attribute attr;
};

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

class CCObject {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    char pad1[0x1ac - 0x14];
    unsigned char visible;
    char pad2[0x259 - 0x1ad];
    unsigned char isPlotDestination;
    unsigned char isPlotGiver;
    void UpdatePlotMarker();
};

// FUNCTION: 0x006979A0
void CCObject::UpdatePlotMarker()
{
    std::wstring icon(L"");
    if (visible != 0 && g_ClientOptions != 0) {
        if (g_ClientOptions->attr.Get() != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0) {
                unsigned int id = attr4.Get();
                if (party->IsInParty(id) == 0) {
                    if (isPlotDestination != 0) {
                        ((ECBase::ECString*)&icon)->Assign(L"PlotDestination");
                    } else {
                        if (isPlotGiver == 0) goto done;
                        ((ECBase::ECString*)&icon)->Assign(L"PlotGiver");
                    }
                }
            }
        }
    }
done:
    FloatyLayer::Get()->ShowFloatyIcon(this, &icon);
}
