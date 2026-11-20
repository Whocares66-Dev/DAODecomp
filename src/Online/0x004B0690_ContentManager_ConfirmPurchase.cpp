// Candidate for 0x004B0690 ContentManager::ConfirmPurchase. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(const vector& other);
    ~vector();
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};
}

namespace Core {
class Vector {
public:
    void VectorClear(int flags);
};
}

class GuiSystem {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13(int v);
};

class Notifications {
public:
    int unk0;
    void RemoveByType(int type);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class OfferManager {
public:
    void RequestPurchase(std::vector<unsigned int> ids);
};

class OnlineFeatures {
public:
    char pad0[0xde];
    char field_0xDE;
    char pad1[0x6d1c - 0xdf];
    OfferManager* offerMgr;
    __forceinline OfferManager* GetOfferMgr() { return offerMgr; }
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ContentManager {
public:
    char pad0[0x1f0];
    std::vector<unsigned int> field_0x1F0;
    bool ConfirmPurchase();
};

// FUNCTION: 0x004B0690
bool ContentManager::ConfirmPurchase()
{
    if (EclipseGame::Get() != 0) {
        OfferManager* om =EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        if (om != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->field_0xDE != 0) {
                {
                    if (field_0x1F0.size() != 0) {
                        EclipseGame::Get()->GetOnlineFeatures()->GetOfferMgr()->RequestPurchase(field_0x1F0);
                        ((Core::Vector*)&field_0x1F0)->VectorClear(0);
                        if (g_clientExoApp != 0) {
                            GuiSystem* gs = g_clientExoApp->guiSystem;
                            if (gs != 0) {
                                gs->unk13(0x3d);
                            }
                            CCParty* party = g_clientExoApp->GetParty();
                            if (party != 0) {
                                party = g_clientExoApp->GetParty();
                                party->notifications.RemoveByType(9);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}
