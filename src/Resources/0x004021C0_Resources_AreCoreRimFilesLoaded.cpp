namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
class ResMan {
public:
    int GetRimLoadState(std::wstring* name);
};
ResMan* Manager();
}

namespace Resources {
extern unsigned s_coreRimCount;
extern const wchar_t* s_coreRimNames[4];
bool AreCoreRimFilesLoaded();
}

// FUNCTION: 0x004021C0
bool Resources::AreCoreRimFilesLoaded()
{
    int state;
    bool result = true;
    unsigned i;
    for (i = 0; i < s_coreRimCount; i++)
    {
        const wchar_t* nm = s_coreRimNames[i];
        {
            std::wstring name(nm);
            state = ECResMan::Manager()->GetRimLoadState(&name);
        }
        if (state == 1)
        {
            result = false;
            break;
        }
    }
    return result;
}
