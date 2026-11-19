// Candidate for 0x007B1880 CharGen::ReleaseRims.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
struct ResMan {
    bool ReleaseRim(void* name);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void ReleaseRims();
};

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        std::wstring name(s_rimNames[i]);
        ECResMan::Manager()->ReleaseRim(&name);
    }
}
