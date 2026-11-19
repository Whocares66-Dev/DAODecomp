namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Trim(const wchar_t* chars);
    unsigned int Crc32();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, std::wstring* c);
};

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(void* sound, void* ctx, bool flag, unsigned int* p);
};

extern CRules* g_rules;
extern wchar_t DAT_00ADEE0C;

class CCPlaceable {
public:
    char pad0[0x4f0];
    unsigned short appearance;
    void PlayImpactSound(int material, int ctx);
};

// FUNCTION: 0x0074C110
void CCPlaceable::PlayImpactSound(int material, int ctx)
{
    std::wstring w80;
    unsigned short app = appearance;
    std::wstring w64;
    std::wstring w48;
    if (g_rules->GetString(0x99, material, 0xb49ca166, &w48)) {
        unsigned int crc = ((ECBase::ECString*)&((String*)&((ECBase::ECString*)&w48)->Trim(&DAT_00ADEE0C))->ToLowerAscii())->Crc32();
        if (g_rules->GetString(0x5d, app, crc, &w64)) {
            ((SoundManager*)SoundManager::Get())->PlayOneShot(&w64, (void*)ctx, false, 0);
        }
    }
}
