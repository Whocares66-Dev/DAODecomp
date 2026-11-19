namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class SoundManager {
public:
    static SoundManager* Get();
    void PlayOneShot(void* a, int b, bool c, int d);
};

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

extern CRules* g_rules;

class CCPlaceable {
public:
    char pad0[0x4f0];
    unsigned short appearance;
    void PlayOpenContainerSound();
};

// FUNCTION: 0x0074C2B0
void CCPlaceable::PlayOpenContainerSound()
{
    unsigned short a = appearance;
    std::wstring s;
    if (g_rules->GetString(0x5d, a, 0x98094859, &s)) {
        SoundManager::Get()->PlayOneShot(&s, 0, false, 0);
    }
}
