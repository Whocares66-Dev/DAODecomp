#include <windows.h>
#include "ECBase/ECString.h"

// Declare the file interface locally: its shared header defines a std::wstring stand-in.
#include "ECFileAccess/FileAccess.h"


// Inline adapters preserve the temporary addresses used by the original callers.
class CommandString : public ECBase::ECString {
public:
    __forceinline CommandString() {}
    __forceinline CommandString(const wchar_t* s) : ECBase::ECString(s) {}
    __forceinline CommandString(const char* s) : ECBase::ECString(s) {}
    __forceinline CommandString& operator=(const ECBase::ECString& s) { ECBase::ECString::operator=(s); return *this; }
};

extern ECBase::ECString g_emptyString;
extern unsigned DAT_00AF0444;
extern unsigned DAT_00AF0458;

#include "EclipseGame.h"


#define TRIM(s) (s).Trim(L"\n\r \t=")

#pragma inline_depth(0)
// FUNCTION: 0x00405A40
void EclipseGame::ProcessCommandIni()
{
    ECFileAccess::FileAccess* f = new ECFileAccess::FileAccess((void*)&CommandString(L".\\command.ini"), DAT_00AF0444, DAT_00AF0458, 2);
    ECBase::ECString text;
    CommandString key;
    ECBase::ECString value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f) {
        char* buf = (char*)::operator new(f->Size() + 1);
        if (buf) {
            unsigned n = f->Read(buf, 1, f->Size());
            if (n > 0) {
                text = CommandString(buf);
                while (pos < n) {
                    if (nl > n) break;
                    nl = text.find(10, pos);
                    if (nl <= n) {
                        unsigned eq = (unsigned)text.find_first_of(L" =", pos);
                        if (eq < nl) {
                            key = TRIM(text.CheckedSubstring(pos, eq - pos));
                            value = TRIM(text.CheckedSubstring(eq + 1, nl - eq));
                        } else {
                            key = TRIM(text.CheckedSubstring(pos, nl - pos));
                            value = g_emptyString;
                        }
                        ProcessCommandLineOption(&key, &value, false);
                        pos = nl + 1;
                    }
                }
            }
            ::operator delete(buf);
        }
        delete f;
    }
}
