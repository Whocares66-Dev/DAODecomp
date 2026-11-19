#include <windows.h>

class OnlineFeatures {
public:
    void ClearAchievementStatus(int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class Stub {
public:
    void** GetAddress_0xC();
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    T* At(unsigned int index);
};
}

struct AchievementStatusMessage {
    int pad0;
    int index;
};

namespace GUI {
class GUICommunityFeatures {
public:
    char pad0[0xe8];
    Stub stub_e8;
    char pad1[0x1bc - 0xe8 - 1];
    ECBase::ECDynArray<int> arr1bc;

    bool HandleMessage_ClearAchievementStatusMessage(void* message);
};
}

// FUNCTION: 0x00622010
bool GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage(void* message)
{
    int index;
    if (EclipseGame::Get() != 0) {
        AchievementStatusMessage* msg = (AchievementStatusMessage*)message;
        index = msg->index;
        if (index >= 0) {
            ECBase::ECDynArray<int>* arr = &arr1bc;
            if (index < (arr->first == 0 ? 0 : arr->last - arr->first)) {
                EclipseGame::Get()->GetOnlineFeatures()->ClearAchievementStatus(*arr1bc.At(index));
                void** r = stub_e8.GetAddress_0xC();
                char* obj = (char*)*r;
                void** vtbl = *(void***)(obj + 0x188);
                void (__thiscall *fn)(void*, int) = (void (__thiscall *)(void*, int))vtbl[0x54 / 4];
                fn(obj + 0x188, 0);
                return true;
            }
        }
    }
    return false;
}
