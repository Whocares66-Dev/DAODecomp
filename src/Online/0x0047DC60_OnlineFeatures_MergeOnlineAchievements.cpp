#include <stddef.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
void operator delete(void*);

namespace std {
class string {
public:
    int unk0;
    union {
        char buf[16];
        char* ptr;
    } data;
    unsigned size_, cap_;

    const char* c_str() const {
        return cap_ >= 16 ? data.ptr : data.buf;
    }

    ~string() {
        if (cap_ >= 16)
            operator delete(data.ptr);
        cap_ = 15;
        size_ = 0;
        data.buf[0] = 0;
    }
};

class wstring {
public:
    int pad[7];
    string FUN_004C3AE0();
};
}

namespace Fesl {
class FeslDateTime {
public:
    short unk0, unk2, unk4, year;
    __int64 ToTime64();
};
}

class Achievement {
public:
    std::wstring id, name;
    char pad38[0xd4 - 0x38];
    std::wstring date;
    char padF0[0x10c - 0xf0];
    bool unk10C;
    char unk10D;
    bool unk10E;
    char pad10F[0x124 - 0x10f];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned size() const {
        if (!first)
            return 0;
        return last - first;
    }

    __forceinline T& checked(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    T& operator[](unsigned i) {
        if (i < size())
            return checked(i);
        return s_default;
    }

    T* At(unsigned);
};
}

class FeslAchievement {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual bool v1C();
    virtual Fesl::FeslDateTime* v20();
};

class FeslAchievementList {
public:
    virtual void v0();
    virtual void v4();
    virtual FeslAchievement* v8(const char*);
};

class FeslAchievementCategory {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual FeslAchievementList* vC();
};

class FeslAchievementManager {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual FeslAchievementCategory* v28(const char*);
};

class FeslConnection {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual FeslAchievementManager* v3C();
};

FeslConnection* FUN_0041E250();

namespace DateTimeLocalization {
void __cdecl FormatDate(unsigned __int64, std::wstring*);
}

class OnlineFeatures {
public:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
    void MergeOnlineAchievements();
};

// FUNCTION: 0x0047DC60
void OnlineFeatures::MergeOnlineAchievements() {
    {
        FeslAchievementList* list;
        (FeslAchievementList* volatile&)list = 0;
        if (FUN_0041E250()) {
            FeslAchievementManager* manager = FUN_0041E250()->v3C();
            if (manager) {
                FeslAchievementCategory* category = manager->v28("default");
                if (category)
                    (FeslAchievementList* volatile&)list = category->vC();
            }
        }

        for (unsigned i = 0; i < achievements.size(); ++i) {
            if (achievements[i].unk10C)
                achievements[i].unk10E = true;
            if (list) {
                FeslAchievement* award = list->v8(achievements[i].id.FUN_004C3AE0().c_str());
                if (award) {
                    if (award->v1C()) {
                        achievements[i].unk10C = true;
                        achievements[i].unk10E = true;
                    }
                    Fesl::FeslDateTime* date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &achievements.At(i)->date);
                }
            }
        }
    }

    {
        FeslAchievementList* list;
        (FeslAchievementList* volatile&)list = 0;
        if (FUN_0041E250()) {
            FeslAchievementManager* manager = FUN_0041E250()->v3C();
            if (manager) {
                FeslAchievementCategory* category = manager->v28("specialization");
                if (category)
                    (FeslAchievementList* volatile&)list = category->vC();
            }
        }

        for (unsigned i = 0; i < achievements.size(); ++i) {
            if (achievements[i].unk10C)
                achievements[i].unk10E = true;
            if (list) {
                FeslAchievement* award = list->v8(achievements[i].id.FUN_004C3AE0().c_str());
                if (award) {
                    if (award->v1C()) {
                        achievements[i].unk10C = true;
                        achievements[i].unk10E = true;
                    }
                    Fesl::FeslDateTime* date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &achievements[i].date);
                }
            }
        }
    }
}
