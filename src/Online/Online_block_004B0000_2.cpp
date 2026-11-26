#include <windows.h>
#include "ECBase/ECString.h"

namespace Core {
class Vector {
public:
    void VectorClear(int flags);
};
}

class ContentManager {
public:
    int pad0[0x1f0 / 4];
    Core::Vector purchaseList;
    bool ClearPurchaseList();
};

extern "C" void _WriteBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_WriteBarrier, _ReadWriteBarrier)

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K&);
    char pad0[0x60];
};
}

namespace ECBase {
struct AddInRecord {
    char pad0[0x1c];
    ECString name;
    char pad38[0xc4];
    ECString version;
    char pad118[0x44];
    char enabled;
    char unk15D;
    char active;
    char pad15F[0x145];
};

template<class T> class ECDynArray {
public:
    char pad0[4];
    T* begin;
    T* end;
    static T s_default;
    unsigned GetCount();

    // Keep the first bounds check branched while retaining its cached pointer.
    __forceinline T& FirstAt(unsigned i) {
        if (begin) {
            unsigned n = (unsigned)(end - begin);
            if (i < n) {
                _WriteBarrier();
                return begin[i];
            }
        }
        return s_default;
    }

    // The subsequent accesses reload the element pointer after the bounds check.
    __forceinline T& operator[](unsigned i) {
        if (begin) {
            unsigned n = (unsigned)(end - begin);
            if (i < n) {
                _ReadWriteBarrier();
                return begin[i];
            }
        }
        return s_default;
    }
};
}

class OnlineFeatures {
public:
    char pad0[0x6be8];
    ECBase::ECString token;
    __forceinline bool HasToken() const { return !token.empty(); }
    ECBase::ECString GetSku();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    ECBase::ECDynArray<ECBase::AddInRecord>* GetAddInManager();
};

class Stub {
public:
    ECBase::ECString& GetAddress_0xC();
    long GetDword_0x0();
    char pad0[0x28];
};

class CClientOptions {
public:
    char pad0[0x118];
    Stub locale;
    Stub voice;
};
extern CClientOptions* g_ClientOptions;

namespace EngineServices {
Stub* GetBuildVersion();
}

namespace Online {
class HttpRequest {
public:
    unsigned char enabled;
    unsigned type;
    stdext::hash_map<ECBase::ECString, ECBase::ECString> map1;
    stdext::hash_map<ECBase::ECString, ECBase::ECString> map2;
    void AddDefaultParameters();
};
}

namespace {
// Word-aligned storage lets VC8 reuse the original stack slots for request
// keys and values. ECString owns the characters throughout each lifetime.
class ParameterText {
public:
    __forceinline explicit ParameterText(const wchar_t* value) {
        text()->ECString::ECString(value);
    }
    __forceinline ~ParameterText() { text()->~ECString(); }
    __forceinline operator const ECBase::ECString&() { return *text(); }

private:
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    __forceinline ECBase::ECString* text() {
        return reinterpret_cast<ECBase::ECString*>(storage);
    }
    ParameterText(const ParameterText&);
    ParameterText& operator=(const ParameterText&);
};
}

class PRCGUIShared {
public:
    int StaticClassInfo();
    int GetClassInfo();
};

// From src/Online/0x004B07B0_ContentManager_ClearPurchaseList.cpp
// FUNCTION: 0x004B07B0
bool ContentManager::ClearPurchaseList()
{
    purchaseList.VectorClear(0);
    return true;
}

// From src/Online/0x004B1E30_Online_HttpRequest_AddDefaultParameters.cpp
// FUNCTION: 0x004B1E30
void Online::HttpRequest::AddDefaultParameters() {
    static const wchar_t* s_addinNameFormat = L"addinName%d";
    static const wchar_t* s_addinVersionFormat = L"addinVersion%d";

    stdext::hash_map<ECBase::ECString, ECBase::ECString>* params = 0;
    EclipseGame* game = EclipseGame::Get();
    {
        ParameterText value(L"DAO");
        ParameterText key(L"User-Agent");
        map2[key] = value;
    }
    {
        ParameterText value(L"header");
        ParameterText key(L"Accept");
        map2[key] = value;
    }
    {
        ParameterText value(L"application/x-www-form-urlencoded; charset=\"utf-8\"");
        ParameterText key(L"Content-Type");
        map2[key] = value;
    }
    {
        ParameterText value(L"no-cache");
        ParameterText key(L"Cache-Control");
        map2[key] = value;
    }
    {
        ParameterText value(L"dragonage_na");
        ParameterText key(L"contentId");
        params = &map1;
        (*params)[key] = value;
    }
    if (game && !game->GetOnlineFeatures()->GetSku().empty()) {
        ParameterText key(L"SKU");
        (*params)[key] = game->GetOnlineFeatures()->GetSku();
    }

    CClientOptions* options = g_ClientOptions;
    if (options) {
        {
            ParameterText key(L"locale");
            (*params)[key] = options->locale.GetAddress_0xC();
        }
        {
            ParameterText key(L"VOLanguage");
            (*params)[key] = options->voice.GetAddress_0xC();
        }
    }

    Stub* version = EngineServices::GetBuildVersion();
    if (version) {
        {
            ParameterText key(L"version");
            (*params)[key] = ECBase::ECString(version->GetDword_0x0(), 0);
        }
    }

    if (game) {
        if (game->GetOnlineFeatures()->HasToken()) {
            ParameterText key(L"token");
            (*params)[key] = game->GetOnlineFeatures()->token;
        }
        ECBase::ECDynArray<ECBase::AddInRecord>* records = game->GetAddInManager();
        wchar_t buffer[64];
        for (unsigned i = 0; i < records->GetCount(); ++i)
            if (records->FirstAt(i).enabled && (*records)[i].active) {
                wsprintfW(buffer, s_addinNameFormat, i);
                {
                    ParameterText key(buffer);
                    (*params)[key] = (*records)[i].name;
                }
                wsprintfW(buffer, s_addinVersionFormat, i);
                {
                    ParameterText key(buffer);
                    (*params)[key] = (*records)[i].version;
                }
            }
    }
}

// From src/Online/0x004B2910_PRCGUIShared_GetClassInfo.cpp
// FUNCTION: 0x004B2910
int PRCGUIShared::GetClassInfo()
{
    return StaticClassInfo();
}
