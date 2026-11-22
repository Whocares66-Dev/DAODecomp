#pragma strict_gs_check(on)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Preserve the original out-of-line string lifetime and assignment entries.
struct InstallString_FUN_004C0DB0 : std::wstring {
    ~InstallString_FUN_004C0DB0();
    std::wstring& FUN_004C2AB0(const std::wstring& value);
};
struct FUN_004C2480 : InstallString_FUN_004C0DB0 {
    FUN_004C2480(const wchar_t* value);
};
extern "C" void __cdecl _invalid_parameter_noinfo();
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
        FUN_004C2480 local(L"-auto -restartgame -rqst");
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
        ((InstallString_FUN_004C0DB0&)game->unk1C4).FUN_004C2AB0(local);
        EclipseGame::Get()->Restart(true);
    }
}



