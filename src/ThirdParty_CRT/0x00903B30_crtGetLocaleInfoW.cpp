// Candidate for 0x00903B30 __crtGetLocaleInfoW. Check: python tools/daocheck.py <this file>

struct localeinfo_struct;

// Thread data: the flags word at +0x70 is the one this function clears a bit of.
struct LocaleThreadData {
    char pad0[0x70];
    unsigned int flags70;
};

// Saves the thread's locale state and restores it on scope exit.
class _LocaleUpdate {
public:
    _LocaleUpdate(localeinfo_struct* locinfo) throw();   // 0x008E18C1, ret 4
    ~_LocaleUpdate() {
        if (updated) {
            ptd->flags70 &= 0xfffffffd;
        }
    }
    int unk0;
    int unk4;
    LocaleThreadData* ptd;
    char updated;
};

// 0x009039F5: __cdecl, six stack arguments, plain ret.
int __cdecl __crtGetLocaleInfoW_stat(_LocaleUpdate* lu, unsigned long p2, unsigned long p3,
                                      wchar_t* p4, int p5, int p6) throw();

// FUNCTION: 0x00903B30
#pragma optimize("y", off)
#pragma optimize("s", on)
int __cdecl __crtGetLocaleInfoW(localeinfo_struct* param_1, unsigned long param_2, unsigned long param_3,
                                 wchar_t* param_4, int param_5, int param_6)
{
    _LocaleUpdate local(param_1);
    // Note: parameter types above match the callee's; the pushes come straight from [ebp+x].
    return __crtGetLocaleInfoW_stat(&local, param_2, param_3, param_4, param_5, param_6);
}

