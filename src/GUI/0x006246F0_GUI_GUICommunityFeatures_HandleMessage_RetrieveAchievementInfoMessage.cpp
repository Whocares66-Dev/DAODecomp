#include <windows.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* At(unsigned int index);
    __forceinline int Count() { if (first == 0) return 0; return last - first; }
};
}

namespace SmartData {
template<class T, class A, class B, class C> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(T value);
    T Get();
    int unk4;
    int unk8;
    int unkC;
};
}

class EclipseGame;

class OnlineFeatures {
public:
    class Achievement {
    public:
        char pad[0x124];
        ~Achievement();
    };
    Achievement GetAchievement(int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUICommunityFeatures {
public:
    struct GUIAchievementInfo {
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual ~GUIAchievementInfo();
        GUIAchievementInfo(void* record);
        char pad[0x1a8 - 4];
    };
    char pad0[0xe8];
    SmartData::Attribute<GUIAchievementInfo*, int, int, int> attr0e8;
    char pad1[0x1bc - 0xf8];
    ECBase::ECDynArray<unsigned int> field1bc;
    bool HandleMessage_RetrieveAchievementInfoMessage(void* message);
};
}

// FUNCTION: 0x006246F0
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage(void* message)
{
    GUICommunityFeatures* self = this;
    if (EclipseGame::Get() != 0) {
        register int index = ((int*)message)[1];
        if (index >= 0) {
            int count = self->field1bc.Count();
            if (index < count) {
                OnlineFeatures::Achievement ach = EclipseGame::Get()->GetOnlineFeatures()->GetAchievement(*self->field1bc.At(index));
                if (self->attr0e8.Get() != 0) {
                    delete self->attr0e8.Get();
                    self->attr0e8.SetValue(0);
                }
                self->attr0e8.SetValue(new GUIAchievementInfo(&ach));
                return true;
            }
        }
    }
    return false;
}
