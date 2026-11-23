#pragma strict_gs_check(on)
#pragma inline_depth(1)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Use the verified string storage with the original out-of-line lifetime calls.
struct ProfileString_FUN_004C0DB0 : ECBase::ECString {
    ProfileString_FUN_004C0DB0(const ECBase::ECString& value) : ECBase::ECString(value) {}
    ~ProfileString_FUN_004C0DB0();
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString& value);
};
namespace Gff4 {
class File {
public:
    void GetRootRef(void* out);
};
}

class OnlineFeatures {
public:
    bool SelectProfileForAccount();
private:
    void LoadOrCreateProfile();
    void ResetAchievements();
    unsigned char LoadProfile(void* root, void* name, unsigned char useDefault);
    unsigned char AddProfileAccount(void* root, void* name);
    char pad0[0x6B94];
    ECBase::ECString strA;      // this+0x6b94
    char padA[0xA8 - sizeof(ECBase::ECString)];
    ECBase::ECString strB;      // this+0x6c3c
    char pad2[0x6F10 - 0x6C3C - sizeof(ECBase::ECString)];
    Gff4::File* file6F10;
};

// FUNCTION: 0x0048A770
bool OnlineFeatures::SelectProfileForAccount()
{
    if (strB.EqualsNoCase(L"default") != 1) {
        if (!(strB == strA)) {
            LoadOrCreateProfile();
            ResetAchievements();
            if (file6F10 != 0) {
                int root[3];
                file6F10->GetRootRef(root);
                if (root[0] != 0) {
                    ProfileString_FUN_004C0DB0 copy(strB);
                    if (LoadProfile(root, &strA, 0)) {
                        ((ProfileString_FUN_004C0DB0&)strB).FUN_004C2AB0(copy);
                        return true;
                    }
                    AddProfileAccount(root, &strA);
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}


