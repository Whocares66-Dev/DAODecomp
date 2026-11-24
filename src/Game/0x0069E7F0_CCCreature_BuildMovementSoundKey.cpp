// Candidate for 0x0069E7F0 CCCreature::BuildMovementSoundKey.

#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline

class Creature;
extern const wchar_t DAT_00adee0c[];

class String {
public:
    std::wstring ToLowerAscii();
};

namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
}

class CCCreature {
public:
    char pad0[0x930];
    int unk930;

    bool BuildMovementSoundKey(void* event, void* key);
};

#pragma inline_depth(0)
// FUNCTION: 0x0069E7F0
bool CCCreature::BuildMovementSoundKey(void* event, void* key)
{
    if (Audio::ShouldPlayMovementSound((Creature*)this))
    {
        const wchar_t* name = *(const wchar_t**)((char*)event + 0x1c);
        unsigned int crc = ((ECBase::ECString*)&((String*)&((ECBase::ECString*)&std::wstring(name))->Trim(DAT_00adee0c))->ToLowerAscii())->Crc32();
        ((int*)key)[0] = 2;
        ((int*)key)[2] = unk930;
        ((int*)key)[1] = crc;
        return true;
    }
    return false;
}


