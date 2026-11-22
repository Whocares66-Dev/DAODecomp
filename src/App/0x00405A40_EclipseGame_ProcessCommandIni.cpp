namespace std { struct wstring; }
namespace std {
struct _String_val {
    int p0;
};
struct wstring : public _String_val {
    wchar_t buf[8];
    int p1, p2;
    wstring();
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& o);
    unsigned find(wchar_t c, unsigned pos) const;
    unsigned FUN_004C1090(const wchar_t* s, unsigned pos) const;
    wstring substr(unsigned pos, unsigned n) const;
};
}
namespace ECBase {
struct ECString : public std::wstring {
    ECString() {}
    ECString(const wchar_t* s) : std::wstring(s) {}
    ECString(const char* s) : std::wstring(s) {}
    ECString& operator=(const std::wstring& o) { std::wstring::operator=(o); return *this; }
    std::wstring Trim(const wchar_t* chars);
};
}
void* operator_new(unsigned int size);
void operator_delete(void* p);
extern std::wstring g_emptyString;
extern unsigned DAT_00AF0444;
extern unsigned DAT_00AF0458;

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(std::wstring& path, unsigned int access, unsigned int disposition, int accessHint);
    int pad[17];
    virtual ~FileAccess();
    unsigned int Size();
    unsigned long Read(void* buf, unsigned int size, unsigned int count);
};
}

class EclipseGame {
public:
    void ProcessCommandIni();
    void ProcessCommandLineOption(ECBase::ECString* key, std::wstring* value, bool applyDirs);
};

#define TRIM(s) ((ECBase::ECString&)(s)).Trim(L"\n\r \t=")

// FUNCTION: 0x00405A40
void EclipseGame::ProcessCommandIni()
{
    ECFileAccess::FileAccess* f = new ECFileAccess::FileAccess(ECBase::ECString(L".\\command.ini"), DAT_00AF0444, DAT_00AF0458, 2);
    std::wstring text;
    ECBase::ECString key;
    std::wstring value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f) {
        char* buf = (char*)operator_new(f->Size() + 1);
        if (buf) {
            unsigned n = f->Read(buf, 1, f->Size());
            if (n > 0) {
                text = ECBase::ECString(buf);
                while (pos < n) {
                    if (nl > n) break;
                    nl = text.find(10, pos);
                    if (nl <= n) {
                        unsigned eq = text.FUN_004C1090(L" =", pos);
                        if (eq < nl) {
                            key = TRIM(text.substr(pos, eq - pos));
                            value = TRIM(text.substr(eq + 1, nl - eq));
                        } else {
                            key = TRIM(text.substr(pos, nl - pos));
                            value = g_emptyString;
                        }
                        ProcessCommandLineOption(&key, &value, false);
                        pos = nl + 1;
                    }
                }
            }
            operator_delete(buf);
        }
        delete f;
    }
}
