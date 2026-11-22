#include <windows.h>
#define wstring FileAccessWideString
#include "ECFileAccess/FileAccess.h"
#undef wstring
#define wstring HeaderWideString
#pragma inline_depth(0)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#pragma inline_depth(255)
#undef wstring

// Keep the game's out-of-line string entry points on the verified standard layout.
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(const wchar_t*);
    wstring(const char*);
    ~wstring();
    wstring& operator=(const wstring&);
    wstring& operator=(const HeaderWideString&);
    unsigned find(wchar_t, unsigned) const;
};
}

class CommandString : public std::wstring {
public:
    __forceinline CommandString() {}
    __forceinline CommandString(const wchar_t* s) : std::wstring(s) {}
    __forceinline CommandString(const char* s) : std::wstring(s) {}
    __forceinline CommandString& operator=(const std::wstring& s) { std::wstring::operator=(s); return *this; }
    __forceinline CommandString& operator=(const std::HeaderWideString& s) { std::wstring::operator=(s); return *this; }
};

extern std::wstring g_emptyString;
extern unsigned DAT_00AF0444;
extern unsigned DAT_00AF0458;

class EclipseGame {
public:
    void ProcessCommandIni();
    void ProcessCommandLineOption(ECBase::ECString* key, std::wstring* value, bool applyDirs);
};

#define TRIM(s) ((ECBase::ECString&)(s)).Trim((void*)L"\n\r \t=")

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x00405A40
void EclipseGame::ProcessCommandIni()
{
    ECFileAccess::FileAccess* f = new ECFileAccess::FileAccess((void*)&CommandString(L".\\command.ini"), DAT_00AF0444, DAT_00AF0458, 2);
    std::wstring text;
    CommandString key;
    std::wstring value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f) {
        char* buf = (char*)operator_new(f->Size() + 1);
        if (buf) {
            unsigned n = f->Read(buf, 1, f->Size());
            if (n > 0) {
                text = CommandString(buf);
                while (pos < n) {
                    if (nl > n) break;
                    nl = text.find(10, pos);
                    if (nl <= n) {
                        unsigned eq = ((ECBase::ECString&)text).FUN_004C1090((void*)L" =", pos);
                        if (eq < nl) {
                            key = TRIM(((const std::wstring&)text).substr(pos, eq - pos));
                            value = TRIM(((const std::wstring&)text).substr(eq + 1, nl - eq));
                        } else {
                            key = TRIM(((const std::wstring&)text).substr(pos, nl - pos));
                            value = g_emptyString;
                        }
                        ProcessCommandLineOption((ECBase::ECString*)&key, &value, false);
                        pos = nl + 1;
                    }
                }
            }
            operator_delete(buf);
        }
        delete f;
    }
}
