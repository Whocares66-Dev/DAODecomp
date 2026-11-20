// Candidate for 0x005F1280 AddInsManager::ClearAddInSeenFlags.

struct AddInRecord {
    char pad0[0x160];
    bool unk160;
    char pad1[0x2a4 - 0x161];
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0; T* first; T* last;
    __forceinline unsigned int size() const { return first == 0 ? 0U : (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T>
class ECDynArray {
public:
    std::vector<T> values;
    unsigned int GetCount();
    __forceinline T& At(unsigned int index) {
        if (index < values.size()) {
            return values[index];
        }
        return s_default;
    }
    static T s_default;
};
}

class ContentManager {
public:
    void Refresh(char refresh_wallet, char refresh_content);
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class AddInsManager {
public:
    ECBase::ECDynArray<AddInRecord> records0;
    void ClearAddInSeenFlags();
};

// FUNCTION: 0x005F1280
void AddInsManager::ClearAddInSeenFlags()
{
    bool changed = false;
    unsigned int count = records0.GetCount();
    unsigned int i = 0;
    while (i < count) {
        changed |= records0.At(i).unk160;
        records0.At(i).unk160 = false;
        ++i;
        count = records0.GetCount();
    }

    if (changed) {
        EclipseGame* game = EclipseGame::Get();
        if (game != 0) {
            OnlineFeatures* of = game->GetOnlineFeatures();
            if (of->contentManager != 0) {
                of->contentManager->Refresh(0, 0);
            }
        }
    }
}
