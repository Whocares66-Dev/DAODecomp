namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    int size;
    int cap;
    int pad;
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(const wchar_t* s);
    bool operator==(const ECString& other) const;
    int pad[0x2a];
};
}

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
    ECBase::ECString strB;      // this+0x6c3c
    char pad2[0x6F10 - 0x6C3C - 0xA8];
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
                    std::wstring copy(*(std::wstring*)&strB);
                    if (LoadProfile(root, &strA, 0)) {
                        *(std::wstring*)&strB = copy;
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
