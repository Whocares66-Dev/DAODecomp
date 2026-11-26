#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void vf21(int value);
    Attribute<T, L, S, N>& operator+=(int amount);
    int unk4;
    int unk8;
    int unkC;
};
}

namespace std {
template<class T> class vector {
public:
    unsigned size();
    void push_back(const unsigned& value);
    int unk0;
    T* first;
    T* last;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    T* At(unsigned index);
    unsigned count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) { if (!(n < count())) _invalid_parameter_noinfo(); return *(first + n); }
    __forceinline T* slot(unsigned n) { if (n < count()) return &(*this)[n]; return &s_default; }
    int unk0;
    T* first;
    T* last;
};
}

class AchievementRecord;
__forceinline unsigned SlotCount(ECBase::ECDynArray<AchievementRecord*>* a)
{
    return a->first == 0 ? 0 : (unsigned)(a->last - a->first);
}

class AchievementRecord {
public:
    int pad0[14];
    unsigned char flag38;
    unsigned char pad39[3];
    unsigned unk3c;
    unsigned char pad40[0xd0];
    int v110;
};

class OnlineFeatures {
public:
    ECBase::ECDynArray<AchievementRecord*>* GetAchievementList();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class Core {
public:
    void VectorClear(int value);
};

namespace GUI {
class GUICommunityFeatures {
public:
    char pad0[0xf8];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0f8;
    char pad1[0x1bc - 0x108];
    std::vector<unsigned int> field1bc;
    bool HandleMessage_RetrieveAchievementListMessage(void* message);
};
}

// FUNCTION: 0x00625270
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage(void* message)
{
    if (EclipseGame::Get() != 0) {
    EclipseGame* game = EclipseGame::Get();
    OnlineFeatures* online = game->GetOnlineFeatures();
    ECBase::ECDynArray<AchievementRecord*>* list = online->GetAchievementList();
    if (list != 0) {
    attr0f8.vf21(0);
    ((Core*)&field1bc)->VectorClear(0);
    unsigned index = 0;
    if (index < ((std::vector<unsigned int>*)list)->size()) {
        do {
            AchievementRecord** s = list->slot(index);
            if (*s != 0) {
                s = list->slot(index);
                if ((*s)->flag38 == 1) {
                    s = list->slot(index);
                    if ((*s)->v110 != -1) {
                        attr0f8 += 1;
                        AchievementRecord* r = *list->At(index);
                        field1bc.push_back(r->unk3c);
                    }
                }
            }
            index = index + 1;
        } while (index < (unsigned)((std::vector<unsigned int>*)list)->size());
    }
    return true;
    }
    return true;
    }
    return true;
}

