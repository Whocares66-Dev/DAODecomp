#include "ECBase/ECString.h"

using ECBase::ECString;
class Language { public: static ECString __stdcall CodeToLocaleName(const ECString&); };

// Storage for a temporary created by the game's null-terminated narrow
// constructor (distinct from the counted constructor in ECString.h).
class LocaleName {
    __declspec(align(4)) char storage[sizeof(ECString)];
    ECString* FUN_004C4140(const char* text);
public:
    explicit LocaleName(const char* text) { FUN_004C4140(text); }
    ~LocaleName() { value().~ECString(); }
    ECString& value() { return *reinterpret_cast<ECString*>(storage); }
private:
    LocaleName(const LocaleName&);
    LocaleName& operator=(const LocaleName&);
};

// ABI for the game's assignment operator: destination in ECX, source on stack.
struct StringRef { const ECString* ptr; };
extern ECString* __fastcall FUN_004C2AB0(ECString* dest, StringRef source);
static __forceinline void AssignLocale(ECString& dest, LocaleName& name) {
    StringRef source = { &name.value() };
    FUN_004C2AB0(&dest, source);
}
#pragma strict_gs_check(on)
// FUNCTION: 0x00402390
ECString __stdcall Language::CodeToLocaleName(const ECString& languageCode) {
    ECString result;
    ECString& code = const_cast<ECString&>(languageCode);
    if (code.EqualsNoCase(L"en")) AssignLocale(result, LocaleName("en-us"));
    else if (code.EqualsNoCase(L"fr")) AssignLocale(result, LocaleName("fr-fr"));
    else if (code.EqualsNoCase(L"de")) AssignLocale(result, LocaleName("de-de"));
    else if (code.EqualsNoCase(L"it")) AssignLocale(result, LocaleName("it-it"));
    else if (code.EqualsNoCase(L"es")) AssignLocale(result, LocaleName("es-es"));
    else if (code.EqualsNoCase(L"cz")) AssignLocale(result, LocaleName("cs-cz"));
    else if (code.EqualsNoCase(L"hu")) AssignLocale(result, LocaleName("hu-hu"));
    else if (code.EqualsNoCase(L"pl")) AssignLocale(result, LocaleName("pl-pl"));
    else if (code.EqualsNoCase(L"ru")) AssignLocale(result, LocaleName("ru-ru"));
    return result;
}
