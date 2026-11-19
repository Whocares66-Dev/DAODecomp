namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Stub {
void NoOp(int x);
}

namespace ECResMan {
class ResMan {
public:
    void LoadRim(std::wstring* name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* Manager();
}

namespace Resources {
extern unsigned s_coreRimCount;
extern int s_coreRimTags[4];
extern const wchar_t* s_coreRimNames[4];
void LoadCoreRimFiles();
}

// FUNCTION: 0x00402100
void Resources::LoadCoreRimFiles()
{
    unsigned i = 0;
    if (s_coreRimCount > i)
    {
        do
        {
            Stub::NoOp(s_coreRimTags[i]);
            {
                std::wstring name(s_coreRimNames[i]);
                ECResMan::Manager()->LoadRim(&name, true, 0, 0, 0x186a4, -1, -1);
            }
            Stub::NoOp(s_coreRimTags[i]);
            i++;
        } while (i < s_coreRimCount);
    }
}
