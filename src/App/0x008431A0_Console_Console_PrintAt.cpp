extern "C" void __cdecl _invalid_parameter_noinfo();
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template<class K, class V> class map {
public:
    int pad[2];
    V& operator[](const K& key);
};
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    unsigned size;
    unsigned cap;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
    wstring substr(unsigned pos, unsigned count) const;
    const wchar_t* c_str() const { const wchar_t* p; if (cap >= 8) p = *(wchar_t* const*)buf; else p = buf; _ReadWriteBarrier(); return p; }
    wchar_t at(unsigned i) const { unsigned n = size; _ReadWriteBarrier(); if (i > n) return 0; const wchar_t* p; if (cap >= 8) p = *(wchar_t* const*)buf; else p = buf; return p[i]; }
    unsigned length() const { return size; }
};
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    vector(unsigned count);
    ~vector();
    void push_back(const T& v);
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    unsigned size() const { T* p = first; if (p == 0) return 0; return (unsigned)(last - p); }
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
};
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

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
    if (((std::wstring*)text)->size == 0)
        return 0;
        std::vector<std::wstring> lines(0);
        int start = 0;
        int i = 0;
        for (;;) {
            if (((std::wstring*)text)->at(i) == 10 || ((std::wstring*)text)->at(i) == 0) {
                static std::wstring s_line;
                s_line = ((std::wstring*)text)->substr(start, i - start + 1);
                lines.push_back(s_line);
                start = i + 1;
            }
            if (((std::wstring*)text)->at(i) == 0) {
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
                cs->SetText((k < lines.size() ? &lines[k] : (const std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default)->c_str());
                cs->vf14(seconds);
            } else {
                cs = new ::Console::ConsoleString((k < lines.size() ? &lines[k] : (const std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default)->c_str(), seconds);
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

