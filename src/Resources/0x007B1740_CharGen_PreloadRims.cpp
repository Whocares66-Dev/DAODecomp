namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
struct ResMan {
    void LoadRim(void* name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void PreloadRims();
};

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        std::wstring name(s_rimNames[i]);
        ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
    }
}
