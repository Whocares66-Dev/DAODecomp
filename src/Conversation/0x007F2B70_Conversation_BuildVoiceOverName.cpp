#pragma strict_gs_check(on)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Member-call entry points used by this routine but absent from the string header.
struct VoiceNameOps {
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString& rhs);
    ECBase::ECString FUN_004C3420(const wchar_t*) const;
    ECBase::ECString& FUN_004C2840(unsigned long, const wchar_t*) throw();
};
struct FormattedLine {
    wchar_t storage[sizeof(ECBase::ECString)/sizeof(wchar_t)];
    __forceinline FormattedLine(int value, ECBase::ECString*& formatted) {
        formatted = &reinterpret_cast<VoiceNameOps*>(storage)->FUN_004C2840(value, 0);
    }
    __forceinline ~FormattedLine() { reinterpret_cast<ECBase::ECString*>(storage)->~ECString(); }
};
namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class CCParty {
public:
    char pad0[0x1e8];
    SmartData::Attribute<unsigned> leader;
    __forceinline SmartData::Attribute<unsigned>* Leader() { return &leader; }
};

class CCCreature {
public:
    unsigned char GetGender();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

class SoundManager {
public:
    static SoundManager* Get();
    bool EventExists(const ECBase::ECString& name);
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    static void BuildVoiceOverName(int lineStrref, const ECBase::ECString& bankName,
                                  ECBase::ECString* outEventPath, ECBase::ECString* outLineName);
};

// FUNCTION: 0x007F2B70
void Conversation::BuildVoiceOverName(int lineStrref, const ECBase::ECString& bankName,
                                      ECBase::ECString* outEventPath, ECBase::ECString* outLineName)
{
    ECBase::ECString base;
    ECBase::ECString::Format(&base, (unsigned short*)L"%ls/VO/%ld", bankName.c_str(), lineStrref);

    CCCreature* creature;
    bool female = g_clientExoApp &&
        (creature = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->Leader()->Get())) &&
        creature->GetGender() == 2 && SoundManager::Get()->EventExists(reinterpret_cast<VoiceNameOps&>(base).FUN_004C3420(L"_f"));

    const wchar_t* suffix = female ? L"_f" : L"_m";
    if (outEventPath)
        reinterpret_cast<VoiceNameOps*>(outEventPath)->FUN_004C2AB0(reinterpret_cast<VoiceNameOps&>(base).FUN_004C3420(suffix));
    if (outLineName) {
        ECBase::ECString* formatted;
        reinterpret_cast<VoiceNameOps*>(outLineName)->FUN_004C2AB0((FormattedLine(lineStrref, formatted), reinterpret_cast<VoiceNameOps*>(formatted)->FUN_004C3420(suffix)));
    }
}



