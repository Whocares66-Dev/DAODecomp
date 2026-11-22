// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#include <string.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class Char> class allocator;
template<class Char> struct char_traits;
template<class Char, class Traits = char_traits<Char>, class Alloc = allocator<Char> >
class basic_string {
    int allocatorStorage;
    union {
        Char buffer[8];
        Char* heap;
    };
    unsigned length;
    unsigned capacity;

    __forceinline Char* data() {
        return 8 <= capacity ? heap : buffer;
    }

public:
    class iterator {
        basic_string* owner;
        Char* ptr;
    public:
        __forceinline iterator(Char* value, basic_string* str) : owner(str), ptr(value) {
            if (!(value != 0 && str->data() <= value && value <= str->data() + str->length))
                _invalid_parameter_noinfo();
        }
    };

    __forceinline basic_string() {
        capacity = 7;
        length = 0;
        buffer[0] = 0;
    }
    ~basic_string();
    iterator erase(iterator first, iterator last);
    __forceinline iterator begin() { return iterator(data(), this); }
    __forceinline iterator end() { return iterator(data() + length, this); }
};

typedef basic_string<wchar_t> wstring;
}

class CLCDBase {
public:
    CLCDBase();
    virtual ~CLCDBase();
private:
    SIZE m_Size;
    POINT m_Origin;
    BOOL m_bVisible, m_bInverted;
    POINT m_ptLogical;
    SIZE m_sizeLogical;
    int m_nBkMode, m_objectType;
};

class CLCDText : public CLCDBase {
public:
    CLCDText();
    virtual ~CLCDText();
private:
    std::wstring m_sText;
    HFONT m_hFont;
    COLORREF m_crColor;
    unsigned m_nTextLength;
    UINT m_nTextFormat;
    BOOL m_bRecalcExtent;
    DRAWTEXTPARAMS m_dtp;
    int m_nTextAlignment;
    SIZE m_sizeVExtent, m_sizeHExtent;
};

// Initializes the LCD text, font, drawing parameters and measured extents.
// FUNCTION: 0x0089B350
CLCDText::CLCDText() {
    _ReadWriteBarrier();
    m_nTextLength = 0;
    m_hFont = NULL;
    // VC8 implements clear() by erasing the checked iterator range.
    m_sText.erase(m_sText.begin(), m_sText.end());
    m_crColor = RGB(255, 255, 255);
    m_bRecalcExtent = TRUE;
    ZeroMemory(&m_dtp, sizeof(m_dtp));
    m_dtp.cbSize = sizeof(m_dtp);
    m_nTextFormat = DT_LEFT | DT_NOPREFIX;
    _ReadWriteBarrier();
    m_nTextAlignment = DT_LEFT;
    ZeroMemory(&m_sizeVExtent, sizeof(m_sizeVExtent));
    ZeroMemory(&m_sizeHExtent, sizeof(m_sizeHExtent));
}
