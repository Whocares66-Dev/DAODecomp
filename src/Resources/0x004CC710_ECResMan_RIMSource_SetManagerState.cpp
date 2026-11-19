namespace std {
struct wstring {
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
    ~wstring();
};
}

namespace ECResMan {
struct ResMan {
    void SetRimState(std::wstring* name, int state);
};

ResMan* Manager();

struct ResourceSource {
    std::wstring GetFileName();
};

struct RIMSource : ResourceSource {
    void SetManagerState(int status);
};
}

// FUNCTION: 0x004CC710
void ECResMan::RIMSource::SetManagerState(int status)
{
    std::wstring name = GetFileName();
    Manager()->SetRimState(&name, status);
}
