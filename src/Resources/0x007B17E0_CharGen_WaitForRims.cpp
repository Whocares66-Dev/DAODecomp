namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
struct ResMan {
    int GetRimLoadState(void* name);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void WaitForRims();
};

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        int state;
        do {
            std::wstring name(s_rimNames[i]);
            state = ECResMan::Manager()->GetRimLoadState(&name);
        } while (state == 1);
    }
}
