// Candidate for 0x006A73E0 CCCreature::HandleMessage_DisplayFloatyMessage.

#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
namespace GUI {
class GUIFloatyLayer {
public:
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CClientOptions {
public:
    char pad0[0xD8];
    unsigned char field_D8[0x10];
    unsigned char field_E8[0x10];
};

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

class Stub {
public:
    unsigned char GetByte_0xC();
};

namespace SmartData {
template<class T>
class Attribute {
public:
    unsigned int Get();
    int value;
};
}

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<int> attr4;  // 0x004
    char pad1[0x4E8 - 8];
    char isHostile[0x10];  // 0x4E8 SmartData::Attribute<bool>
    bool HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg);
};

// FUNCTION: 0x006A73E0
bool CCCreature::HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        return false;
    }
    bool inParty = party->IsInParty(attr4.Get()) == 1;
    int style = msg->unk24;
    if (style != 1 && style != 2)
    {
        FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
        return true;
    }
    CClientOptions* opts = g_ClientOptions;
    if (!inParty || !((Stub*)opts->field_D8)->GetByte_0xC())
    {
        if (!((Stub*)&isHostile)->GetByte_0xC())
        {
            return true;
        }
        if (!((Stub*)opts->field_E8)->GetByte_0xC())
        {
            return true;
        }
    }
    FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
    return true;
}
