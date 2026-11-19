namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class GUICredits {
public:
    static unsigned __stdcall CountNewlines(std::wstring* text);
};
}

// FUNCTION: 0x0071F8B0
unsigned __stdcall GUI::GUICredits::CountNewlines(std::wstring* text)
{
    int* w = (int*)text;
    const wchar_t* s;
    if ((unsigned)w[6] >= 8) {
        s = (const wchar_t*)w[1];
    } else {
        s = (const wchar_t*)&w[1];
    }
    unsigned r = 0;
    unsigned i = 0;
    unsigned n = (unsigned)w[5];
    n = n - 1;
    if (n != 0) {
        do {
            if (s[i] == 0xd && s[i + 1] == 10) {
                r = r + 1;
            }
            i = i + 1;
        } while (i < n);
    }
    return r;
}
