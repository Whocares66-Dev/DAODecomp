namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    char pad[0x10];
    T Get();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CClientExoApp {
public:
    void* LoadGameFromFile(void* path);
};

extern CClientExoApp* g_clientExoApp;

class SaveLoadProxy {
public:
    char pad0[0xac];
    SmartData::Attribute<int> mode;
    char pad1[0x134 - 0xac - 0x10];
    int list134;
    bool CanSaveOrLoad();
    void ChooseHeroAndRefreshSaves();
    bool FindResumePath(void* outPath);
    bool HandleMessage_ResumeGameMessage(int message);
};

struct SaveFileInfo;
struct DynArray {
    int unk0;
    SaveFileInfo** first;
    SaveFileInfo** last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};

// FUNCTION: 0x006D15E0
bool SaveLoadProxy::HandleMessage_ResumeGameMessage(int message)
{
    if (CanSaveOrLoad()) {
        if (mode.Get() != 1) {
            ChooseHeroAndRefreshSaves();
            DynArray* p = (DynArray*)((Stub*)&list134)->GetAddress_0xC();
            if (p->size() > 0) {
                std::wstring path;
                if (FindResumePath(&path)) {
                    g_clientExoApp->LoadGameFromFile(&path);
                }
            }
        }
    }
    return true;
}
