extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECString.h"
#include <map>
#include <vector>

// Keep vector destruction out of line, as in the original caller.
extern template std::vector<ECBase::ECString>::~vector();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

// Preserve the console accessors' compiler barriers using the real string API.
__forceinline wchar_t ConsoleCharAt(const ECBase::ECString& text, unsigned i)
{
    unsigned n = text.size();
    _ReadWriteBarrier();
    if (i > n) return 0;
    return text.c_str()[i];
}

__forceinline const wchar_t* ConsoleText(const ECBase::ECString& text)
{
    const wchar_t* p = text.c_str();
    _ReadWriteBarrier();
    return p;
}

// The early return preserves the original null-storage size calculation.
// Element access still uses the real vector's checked operator[].
class ConsoleLines : public std::vector<ECBase::ECString> {
public:
    ConsoleLines(unsigned n) : std::vector<ECBase::ECString>(n) {}
    __forceinline unsigned size() const {
        const ECBase::ECString* p = _Myfirst;
        if (p == 0) return 0;
        return unsigned(_Mylast - p);
    }
};

namespace Console {
class ConsoleString {
public:
    virtual ~ConsoleString();
    virtual bool Update(float dt);
    virtual void vf08();
    virtual void* GetColor();
    virtual void vf10();
    virtual void vf14(float seconds);
    virtual void SetText(const wchar_t* text);
    int pad04[14];
    ConsoleString(const wchar_t* text, float timeToLive);
};

class Console {
public:
    int pad0[0x30 / 4];
    std::map<int, void*> unk30;
    int pad1[(0x44 - 0x38) / 4];
    std::map<int, void*> unk44;
    int PrintAt(void* text, int row, int fromBottom, float seconds);
};
}

// FUNCTION: 0x008431A0
int Console::Console::PrintAt(void* text, int row, int fromBottom, float seconds)
{
    if (((ECBase::ECString*)text)->empty())
        return 0;
        ConsoleLines lines(0);
        int start = 0;
        int i = 0;
        for (;;) {
            if (ConsoleCharAt(*(const ECBase::ECString*)text, i) == 10 || ConsoleCharAt(*(const ECBase::ECString*)text, i) == 0) {
                static ECBase::ECString s_line;
                s_line = ((const ECBase::ECString*)text)->CheckedSubstring((unsigned)start, (unsigned)(i - start + 1));
                lines.push_back(s_line);
                start = i + 1;
            }
            if (ConsoleCharAt(*(const ECBase::ECString*)text, i) == 0) {
                break;
            }
            ++i;
        }
        if (fromBottom == 0) {
            text = (char*)this + 0x30;
        } else {
            text = (char*)this + 0x44;
            row = row - 1 + lines.size();
        }
        unsigned k = 0;
        for (;;) {
            if (k >= lines.size()) {
                break;
            }
            void** slot = &((std::map<int, void*>*)text)->operator[](row);
            ::Console::ConsoleString* cs = (::Console::ConsoleString*)*slot;
            if (cs != 0) {
                cs->SetText(ConsoleText(*(k < lines.size() ? &lines[k] : &ECBase::ECDynArray<ECBase::ECString>::s_default)));
                cs->vf14(seconds);
            } else {
                cs = new ::Console::ConsoleString(ConsoleText(*(k < lines.size() ? &lines[k] : &ECBase::ECDynArray<ECBase::ECString>::s_default)), seconds);
                ((std::map<int, void*>*)text)->operator[](row) = cs;
            }
            if (fromBottom == 0) {
                row = row + 1;
            } else {
                row = row - 1;
            }
            ++k;
        }
        return lines.size();
}

