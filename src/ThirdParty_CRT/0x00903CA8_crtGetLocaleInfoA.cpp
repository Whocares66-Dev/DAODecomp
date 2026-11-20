struct threadlocinfo;
struct _locale_tstruct;
struct _tiddata { char pad[0x70]; unsigned flags; };
class _LocaleUpdate {
public:
    void* locinfo;
    void* mbcinfo;
    _tiddata* ptd;
    char updated;
    _LocaleUpdate(_locale_tstruct*);
    ~_LocaleUpdate() { if (updated) ptd->flags &= ~2u; }
};
extern "C" int __cdecl __crtGetLocaleInfoA_stat(_LocaleUpdate*, unsigned long, unsigned long, char*, int, int);
#pragma optimize("s", on)
#pragma optimize("y", off)
// FUNCTION: 0x00903CA8
int __cdecl __crtGetLocaleInfoA(_locale_tstruct* locale, unsigned long id, unsigned long type, char* data, int size, int codepage) {
    _LocaleUpdate update(locale);
    return __crtGetLocaleInfoA_stat(&update, id, type, data, size, codepage);
}


