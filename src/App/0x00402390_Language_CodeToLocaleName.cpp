namespace std {
class wstring {
    char pad[28];
public:
    wstring();
    wstring(const char*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}
    ECString(const char* s) : std::wstring(s) {}

    bool EqualsNoCase(const wchar_t*);
};
}
class Language { public: static ECBase::ECString __stdcall CodeToLocaleName(const ECBase::ECString&); };
// FUNCTION: 0x00402390
ECBase::ECString __stdcall Language::CodeToLocaleName(const ECBase::ECString& languageCode) {
 ECBase::ECString result;
 if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"en")) result.std::wstring::operator=(ECBase::ECString("en-us"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"fr")) result.std::wstring::operator=(ECBase::ECString("fr-fr"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"de")) result.std::wstring::operator=(ECBase::ECString("de-de"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"it")) result.std::wstring::operator=(ECBase::ECString("it-it"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"es")) result.std::wstring::operator=(ECBase::ECString("es-es"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"cz")) result.std::wstring::operator=(ECBase::ECString("cs-cz"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"hu")) result.std::wstring::operator=(ECBase::ECString("hu-hu"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"pl")) result.std::wstring::operator=(ECBase::ECString("pl-pl"));
 else if (const_cast<ECBase::ECString&>(languageCode).EqualsNoCase(L"ru")) result.std::wstring::operator=(ECBase::ECString("ru-ru"));
 return result;
}


