extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
    const wchar_t* c_str() const {
        return capacity >= 8 ? *(const wchar_t* const*)storage : (const wchar_t*)storage;
    }
    int unk0;
    wchar_t storage[8];
    int size;
    unsigned int capacity;

};
}

class EclipseGame;
class OnlineFeatures {
public:
    void SetSaveLoginOptionAndSave();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    void Restart(bool restart);
    char pad0[0x1c0];
    int unk1C0;
    std::wstring unk1C4;
};

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};

template<class T> class ECDynArray {
public:
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& vec_at(unsigned int i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T* At(unsigned int i) {
        if (first == 0 || !(i < Size())) return &s_default;
        return &vec_at(i);
    }
    static T s_default;
    T* first;
    T* last;
};
template<class T> T ECDynArray<T>::s_default;
}

class DADM {
public:
    struct MessageEntry {
        int field0;
        char pad4[0x54];
        int type58;
    };
    void RestartToInstall();
    char pad0[0x1a0];
    ECBase::ECDynArray<MessageEntry*> messages;
};

// FUNCTION: 0x004A5C50
void DADM::RestartToInstall()
{
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->SetSaveLoginOptionAndSave();
    }
    if (EclipseGame::Get() != 0) {
        std::wstring local(L"-auto -restartgame -rqst");
        EclipseGame::Get()->unk1C0 = 1;
        unsigned int i = 0;
        for (;;) {
            if (i >= messages.Size())
                break;
            if (*messages.At(i) != 0) {
                if ((*messages.At(i))->type58 == 0xc) {
                    ECBase::ECString::Format(&local, (unsigned short*)L"%s %d", local.c_str(), (*messages.At(i))->field0);
                }
            }
            ++i;
        }
        EclipseGame* game = EclipseGame::Get();
        game->unk1C4 = local;
        EclipseGame::Get()->Restart(true);
    }
}



