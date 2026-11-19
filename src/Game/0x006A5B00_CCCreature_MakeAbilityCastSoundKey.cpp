// Candidate for 0x006A5B00 CCCreature::MakeAbilityCastSoundKey.

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCCreature;

class CastRecord {
public:
    int unk0;
    int casterId;  // +4
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[1];
    SmartData::Attribute attr4;  // 0x04
    int pad1[(0x930 - 8) / 4];
    unsigned int handBase930;    // 0x930 (see below)

    bool EventStringHasPlayHit(void* event);
    CastRecord* GetCastRecord();
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
    bool MakeAbilityCastSoundKey(void* eventString, unsigned int* key);
};

// FUNCTION: 0x006A5B00
bool CCCreature::MakeAbilityCastSoundKey(void* eventString, unsigned int* key)
{
    if (EventStringHasPlayHit(eventString))
    {
        unsigned int uVar4 = 0;
        CastRecord* rec = GetCastRecord();
        if (rec != 0)
        {
            int casterId = rec->casterId;
            if (attr4.Get() == casterId)
            {
                return true;
            }
            CCCreature* c = g_clientExoApp->GetCreatureById(casterId);
            if (c != 0)
            {
                uVar4 = c->handBase930;
            }
        }
        key[0] = 4;
        key[1] = 0x9a;
        key[2] = uVar4;
        key[3] = GetHandWeaponSoundMaterial(eventString, 0);
    }
    return true;
}
