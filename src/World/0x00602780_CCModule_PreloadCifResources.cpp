#include "Resources.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "ECBase/ECDynArray.h"
extern unsigned DAT_00AF0468;

inline Resources::Resources() { ((Stub*)this)->ClearDword_0x0(); }
inline Resources::~Resources() { Release(); }

class OfferManager {
public:
    void GetAddInUidsForModule(void*, bool, void*);
};

class OnlineFeatures {
public:
    char pad[0x6d1c];
    OfferManager* offerMgr;
};

// Additional interfaces used by CIF preloading, absent from Resources.h.
namespace CifInterfaces {
class AddInsManager : public ::AddInsManager {
public:
    void CollectEnabledAddInNames(void*, unsigned char, void*);
};

class EclipseGame : public ::EclipseGame {
public:
    OnlineFeatures* GetOnlineFeatures();
};

} // namespace CifInterfaces

class CCModule {
public:
    char pad[0x470];
    std::vector<Resources> cifs;
    void PreloadCifResources(void*);
};

// FUNCTION: 0x00602780
void CCModule::PreloadCifResources(void* name) {
    ECBase::ECDynArray<ECBase::ECString> unused;
    if (EclipseGame::Get()) {
        ECBase::ECDynArray<ECBase::ECString> names;
        ((CifInterfaces::AddInsManager*)EclipseGame::Get()->GetAddInManager())->CollectEnabledAddInNames(name, 1, &names);
        unsigned i = 0;
        while (i < names.size()) {
            {
                Resources r;
                ECBase::ECString str(names[i]);
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
            ++i;
        }
        if (((CifInterfaces::EclipseGame*)EclipseGame::Get())->GetOnlineFeatures()->offerMgr) {
            ECBase::ECDynArray<ECBase::ECString> offers;
            OnlineFeatures* online = ((CifInterfaces::EclipseGame*)EclipseGame::Get())->GetOnlineFeatures();
            OfferManager* manager = online->offerMgr;
            manager->GetAddInUidsForModule(name, true, &offers);
            for (unsigned i = 0; i < offers.size(); ++i) {
                Resources r;
                ECBase::ECString str(offers[i]);
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
        }
    }
}
