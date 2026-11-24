// Candidate for 0x005F1280 AddInsManager::ClearAddInSeenFlags.
#include "Legacy/AddInRecordStandIns.h"

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<> class ECDynArray<AddInRecord> {
public:
    int unk0;
    AddInRecord* first;
    AddInRecord* last;
    unsigned int GetCount();
    __forceinline unsigned int size() const { return first == 0 ? 0U : (unsigned int)(last-first); }
    __forceinline AddInRecord& checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline AddInRecord& At(unsigned int index) {
        if (index < size()) return checked(index);
        return s_default;
    }
    static AddInRecord s_default;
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
// The accessor at 0x00402900 returns int*. Its only argument is this in ECX.
extern "C" int* __fastcall GetOnlineFeatures(EclipseGame* game);
#pragma comment(linker, "/alternatename:@GetOnlineFeatures@4=?GetOnlineFeatures@EclipseGame@@QAEPAHXZ")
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
        changed |= reinterpret_cast<bool&>(records0.At(i).b160);
        records0.At(i).b160 = false;
        ++i;
        count = records0.GetCount();
    }
    if (changed) {
        EclipseGame* game = EclipseGame::Get();
        if (game != 0) {
            OnlineFeatures* of = reinterpret_cast<OnlineFeatures*>(GetOnlineFeatures(game));
            if (of->contentManager != 0) {
                of->contentManager->Refresh(0, 0);
            }
        }
    }
}

