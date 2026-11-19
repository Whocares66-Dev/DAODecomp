// Candidate for 0x006A51C0 CCCreature::GetSyncTreeName.

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator!=(const std::wstring& other);
};
}

class TwoDimArrayCache {
public:
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_appearanceCache;
extern std::wstring g_emptyString;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;        // 0x7B0
    bool GetSyncTreeName(void* outName);
};

// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(void* outName)
{
    CAppearance* a = appearance;
    bool result = false;
    if (a != 0)
    {
        void* entry = g_appearanceCache.GetEntry(a->appearanceType);
        std::wstring* s = (std::wstring*)outName;
        s->operator=(*(std::wstring*)((char*)entry + 0x60));
        ECBase::ECString* out = (ECBase::ECString*)outName;
        result = out->operator!=(g_emptyString);
    }
    return result;
}
