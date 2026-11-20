// Candidate for 0x0069E7F0 CCCreature::BuildMovementSoundKey.

class Creature;

extern int DAT_00adee0c;

namespace ECBase {
class ECString;
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class String : public std::wstring {
public:
    String(const wchar_t* s) : std::wstring(s) {}
    ECBase::ECString ToLowerAscii();
};

namespace ECBase {
class ECString : public String {
public:
    ECString Trim(void* chars);
    unsigned int Crc32();
};
}

namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
}

class CCCreature {
public:
    char pad0[0x930];
    int unk930;

    bool BuildMovementSoundKey(void* event, void* key);
};

// FUNCTION: 0x0069E7F0
bool CCCreature::BuildMovementSoundKey(void* event, void* key)
{
    if (Audio::ShouldPlayMovementSound((Creature*)this))
    {
        const wchar_t* name = *(const wchar_t**)((char*)event + 0x1c);
        unsigned int crc = static_cast<ECBase::ECString&>(std::wstring(name)).Trim(&DAT_00adee0c).ToLowerAscii().Crc32();
        ((int*)key)[0] = 2;
        ((int*)key)[2] = unk930;
        ((int*)key)[1] = crc;
        return true;
    }
    return false;
}
