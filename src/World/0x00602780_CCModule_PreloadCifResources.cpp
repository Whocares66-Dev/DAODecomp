extern unsigned DAT_00AF0468;

namespace std { class wstring; }
namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

namespace std {
class wstring {
public:
    wstring(const wstring&);
    ~wstring();
    void append(const wchar_t*);
    wchar_t data[14];
};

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

class Stub {
public:
    void ClearDword_0x0();
};

class Resources {
public:
    void* resource;
    Resources() { ((Stub*)this)->ClearDword_0x0(); }
    ~Resources() { Release(); }
    void Release();
    Resources& operator=(const Resources&);
    static Resources FindNoWait(void*, unsigned);
};

class OfferManager {
public:
    void GetAddInUidsForModule(void*, bool, void*);
};

class OnlineFeatures {
public:
    char pad[0x6d1c];
    OfferManager* offerMgr;
};

class AddInsManager {
public:
    void CollectEnabledAddInNames(void*, unsigned char, void*);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    AddInsManager* GetAddInManager();
    OnlineFeatures* GetOnlineFeatures();
};

class CCModule {
public:
    char pad[0x470];
    std::vector<Resources> cifs;
    void PreloadCifResources(void*);
};

// FUNCTION: 0x00602780
void CCModule::PreloadCifResources(void* name) {
    std::vector<std::wstring> unused(0);
    if (EclipseGame::Get()) {
        std::vector<std::wstring> names(0);
        EclipseGame::Get()->GetAddInManager()->CollectEnabledAddInNames(name, 1, &names);
        unsigned i = 0;
        while (i < names.count()) {
            {
                Resources r;
                std::wstring str(names.at(i));
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
            ++i;
        }
        if (EclipseGame::Get()->GetOnlineFeatures()->offerMgr) {
            std::vector<std::wstring> offers(0);
            OnlineFeatures* online = EclipseGame::Get()->GetOnlineFeatures();
            OfferManager* manager = online->offerMgr;
            manager->GetAddInUidsForModule(name, true, &offers);
            for (unsigned i = 0; i < offers.count(); ++i) {
                Resources r;
                std::wstring str(offers.at(i));
                str.append(L".cif");
                r = Resources::FindNoWait(&str, DAT_00AF0468);
                if (r.resource) cifs.push_back(r);
            }
        }
    }
}
