// Candidate for 0x0048C610 OnlineFeatures::OnAchievementListReceived. Check: python tools/daocheck.py <this file>

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
// The game's null-terminated narrow constructor is distinct from the counted
// constructor declared in ECString.h.
class AchievementString {
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
    ECBase::ECString* FUN_004C4140(const char* text);
public:
    explicit AchievementString(const char* text) { FUN_004C4140(text); }
    ~AchievementString() { value().~ECString(); }
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
private:
    AchievementString(const AchievementString&);
    AchievementString& operator=(const AchievementString&);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    void* At(unsigned int index);
    __forceinline unsigned int size() { T* f = first; if (!f) return 0; return (unsigned int)(last - f); }
};
}

struct Achievement {
    char pad[0x124];
};

namespace DateTimeLocalization {
void FormatDate(unsigned long long time, void* outString);
}

__int64 __cdecl _time64(__int64* timer);

struct CClientExoApp {
    char pad0[0x158];
    int unk158;
};
extern CClientExoApp* g_clientExoApp;

class AchievementEntry {
public:
    virtual void vf00();
    virtual const char* GetName();
    virtual const char* GetValue();
};

class AchievementList {
public:
    virtual void vf00();
    virtual int GetCount();
    virtual void vf08();
    virtual AchievementEntry* GetEntry(int index);
};

class OnlineFeatures {
public:
    void OnAchievementListReceived(AchievementList* list, int result, int unused);
    void* GetFeslErrorText(void* out, int code, int a, int b);
    void LoadOrCreateProfile();
private:
    char pad0[0xDA];
    unsigned char unkDA;
    char pad1[0x6B7C - 0xDB];
    std::vector<unsigned int> indices;
    char pad2[0x6EEC - 0x6B8C];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0048C610
void OnlineFeatures::OnAchievementListReceived(AchievementList* list, int result, int unused)
{
    if (result == 0 && list != 0) {
        int i = 0;
        int count = list->GetCount();
        if (count > 0) {
            do {
                AchievementEntry* entry = list->GetEntry(i);
                if (entry != 0) {
                    AchievementString nameW(entry->GetName());
                    AchievementString valueW(entry->GetValue());
                    if (valueW.value().operator==(L"default")
                        && g_clientExoApp != 0 && g_clientExoApp->unk158 != 0) {
                        unsigned int j = 0;
                        ECBase::ECDynArray<Achievement>* arr = &achievements;
                        while (j < arr->size()) {
                            if (((ECBase::ECString*)arr->At(j))->operator==(nameW.value())) {
                                __int64 t;
                                _time64(&t);
                                DateTimeLocalization::FormatDate(t, (char*)arr->At(j) + 0xd4);
                                if (unkDA != 0) {
                                    *((char*)arr->At(j) + 0x10e) = 1;
                                }
                                unsigned int idx = j;
                                indices.push_back(idx);
                            }
                            ++j;
                        }
                    }
                }
                ++i;
            } while (i < list->GetCount());
        }
        if (list->GetCount() > 0) {
            ((OnlineFeatures*)((char*)this - 4))->LoadOrCreateProfile();
        }
    } else {
        char errBuf[0x1c];
        ((OnlineFeatures*)((char*)this - 4))->GetFeslErrorText(errBuf, result, 0, 0);
        ((ECBase::ECString*)errBuf)->~ECString();
    }
}



