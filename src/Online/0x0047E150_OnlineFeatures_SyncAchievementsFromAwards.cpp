#include <time.h>
void __cdecl operator_delete(void*);
namespace std {
class string {
public:
    int unk0;
    union { char buf[16]; char* ptr; } u;
    unsigned size, res;
    ~string() { if (res >= 16) operator_delete(u.ptr); res = 15; size = 0; u.buf[0] = 0; }
    const char* c_str() const { return res >= 16 ? u.ptr : u.buf; }
};
class wstring {
public:
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } u;
    unsigned size, res;
    string FUN_004C3AE0();
};
}
namespace Fesl {
class FeslDateTime {
public:
    int unk0; char f4, f5; short f6;
    __time64_t ToTime64();
};
}
namespace DateTimeLocalization { void __cdecl FormatDate(unsigned __int64, void*); }
class Node {
public:
    virtual void vf00(); virtual void vf04();
    virtual Node* vf08(const char*); virtual Node* vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual unsigned char vf1C(); virtual Fesl::FeslDateTime* vf20();
    virtual void vf24(); virtual Node* vf28(const char*);
};
class Service {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual Node* vf3C();
};
Service* FUN_0041E250();
namespace ECBase {
struct Achievement {
    std::wstring id, name;
    char pad0[0xd4-0x38]; std::wstring date;
    char pad1[0x10c-0xf0]; unsigned char unk10C; char pad2[0x124-0x10d];
};
template<class T> class ECDynArray {
public:
    static T s_default;
    T* At(unsigned index);
    int unk0; T* first; T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(((int)last - (int)first) / (int)sizeof(T)); }
    T& operator[](unsigned i) { if (first == 0 || i >= size()) return s_default; T* volatile* p = (T* volatile*)&first; return (*p)[i]; }
};
}
class OnlineFeatures {
public: void SyncAchievementsFromAwards();
private: char pad0[0x6ef0]; ECBase::ECDynArray<ECBase::Achievement> achievements;
};
// FUNCTION: 0x0047E150
void OnlineFeatures::SyncAchievementsFromAwards() {
    if (FUN_0041E250()) {
        Node* store = FUN_0041E250()->vf3C();
        if (store) {
            for (unsigned i = 0; i < achievements.size(); ++i) {
                Node* x = store->vf28(achievements[i].name.FUN_004C3AE0().c_str());
                if (x) {
                    Node* y = x->vf0C();
                    if (y) {
                        Node* z = y->vf08(achievements.At(i)->id.FUN_004C3AE0().c_str());
                        if (z) {
                            unsigned char v = z->vf1C();
                            achievements.At(i)->unk10C = v;
                            Fesl::FeslDateTime* r = z->vf20();
                            if (r && r->f6 > 0x7b2)
                                DateTimeLocalization::FormatDate(r->ToTime64(), &achievements.At(i)->date);
                        }
                    }
                }
            }
        }
    }
}
