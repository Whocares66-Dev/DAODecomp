#include "Resources.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"
extern unsigned DAT_00AF0468;

namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    static ECBase::ECString s_default;
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int);
    ~vector();
    void push_back(const T&);
    int pad;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned count() {
        if (first) return last - first;
        return 0;
    }
    __forceinline T& at(unsigned i) {
        if (!first || i >= count())
            return ECBase::ECDynArray<ECBase::ECString>::s_default;
        return first[i];
    }
};
}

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
    std::vector<ECBase::ECString> unused(0);
    if (EclipseGame::Get()) {
        std::vector<ECBase::ECString> names(0);
        ((CifInterfaces::AddInsManager*)EclipseGame::Get()->GetAddInManager())->CollectEnabledAddInNames(name, 1, &names);
        unsigned i = 0;
        while (i < names.count()) {
            {
                Resources r;
                ECBase::ECString str(names.at(i));
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
            ++i;
        }
        if (((CifInterfaces::EclipseGame*)EclipseGame::Get())->GetOnlineFeatures()->offerMgr) {
            std::vector<ECBase::ECString> offers(0);
            OnlineFeatures* online = ((CifInterfaces::EclipseGame*)EclipseGame::Get())->GetOnlineFeatures();
            OfferManager* manager = online->offerMgr;
            manager->GetAddInUidsForModule(name, true, &offers);
            for (unsigned i = 0; i < offers.count(); ++i) {
                Resources r;
                ECBase::ECString str(offers.at(i));
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
        }
    }
}
