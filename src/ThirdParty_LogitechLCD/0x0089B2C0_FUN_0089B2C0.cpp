// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <windows.h>


namespace std {
class wstring {
    int allocator;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned capacity;

public:
    ~wstring() {
        if (capacity >= 8) {
            operator delete(ptr);
        }
        capacity = 7;
        size = 0;
        buf[0] = 0;
    }
};
}

class CLCDBase {
public:
    virtual ~CLCDBase();
    int pad[12];
};

class CLCDText : public CLCDBase {
public:
    std::wstring m_sText;
    HFONT m_hFont;
    virtual ~CLCDText();
};

// Deletes the text object's font before its string and base are destroyed.
// FUNCTION: 0x0089B2C0
CLCDText::~CLCDText() {
    if (m_hFont) {
        DeleteObject(m_hFont);
        m_hFont = 0;
    }
}
