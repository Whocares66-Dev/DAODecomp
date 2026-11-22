#include <windows.h>
#include <xstring>
#pragma push_macro("size_type")
#define size_type size_type; __declspec(noinline) basic_string& operator=(const basic_string&) __pragma(pop_macro("size_type"))
#pragma inline_depth(0)
#pragma optimize("", off)
#pragma auto_inline(off)
#define __forceinline __declspec(noinline)
#define throw(...)
#define AssignInt(a, b) AssignInt(a, b); static std::wstring __thiscall FromLong(long, const wchar_t*)
#include "ECBase/ECString.h"
#undef AssignInt
#undef __forceinline
#undef throw
#pragma optimize("", on)
#pragma auto_inline(on)
#pragma inline_depth(8)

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
    std::wstring name;
    char pad38[0xc4];
    std::wstring version;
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
    std::wstring token;
    std::wstring GetSku();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    ECBase::ECDynArray<ECBase::AddInRecord>* GetAddInManager();
};

class Stub {
public:
    std::wstring& GetAddress_0xC();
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
    stdext::hash_map<std::wstring, std::wstring> map1;
    stdext::hash_map<std::wstring, std::wstring> map2;
    void AddDefaultParameters();
};
}

// FUNCTION: 0x004B1E30
void Online::HttpRequest::AddDefaultParameters() {
    static const wchar_t* s_addinNameFormat = L"addinName%d";
    static const wchar_t* s_addinVersionFormat = L"addinVersion%d";

    stdext::hash_map<std::wstring, std::wstring>* params = 0;
    EclipseGame* game = EclipseGame::Get();
    {
        std::wstring value(L"DAO");
        std::wstring key(L"User-Agent");
        map2[key] = value;
    }
    {
        std::wstring value(L"header");
        std::wstring key(L"Accept");
        map2[key] = value;
    }
    {
        std::wstring value(L"application/x-www-form-urlencoded; charset=\"utf-8\"");
        std::wstring key(L"Content-Type");
        map2[key] = value;
    }
    {
        std::wstring value(L"no-cache");
        std::wstring key(L"Cache-Control");
        map2[key] = value;
    }
    {
        std::wstring value(L"dragonage_na");
        std::wstring key(L"contentId");
        params = &map1;
        (*params)[key] = value;
    }
    if (game && game->GetOnlineFeatures()->GetSku()._Mysize) {
        std::wstring key(L"SKU");
        (*params)[key] = game->GetOnlineFeatures()->GetSku();
    }

    CClientOptions* options = g_ClientOptions;
    if (options) {
        {
            std::wstring key(L"locale");
            (*params)[key] = options->locale.GetAddress_0xC();
        }
        {
            std::wstring key(L"VOLanguage");
            (*params)[key] = options->voice.GetAddress_0xC();
        }
    }

    Stub* version = EngineServices::GetBuildVersion();
    if (version) {
        {
            std::wstring key(L"version");
            (*params)[key] = ECBase::ECString::FromLong(version->GetDword_0x0(), 0);
        }
    }

    if (game) {
        if (game->GetOnlineFeatures()->token._Mysize) {
            std::wstring key(L"token");
            (*params)[key] = game->GetOnlineFeatures()->token;
        }
        ECBase::ECDynArray<ECBase::AddInRecord>* records = game->GetAddInManager();
        wchar_t buffer[64];
        for (unsigned i = 0; i < records->GetCount(); ++i)
            if (records->FirstAt(i).enabled && (*records)[i].active) {
                wsprintfW(buffer, s_addinNameFormat, i);
                {
                    std::wstring key(buffer);
                    (*params)[key] = (*records)[i].name;
                }
                wsprintfW(buffer, s_addinVersionFormat, i);
                {
                    std::wstring key(buffer);
                    (*params)[key] = (*records)[i].version;
                }
            }
    }
}
