// Candidate for 0x006A2B80 CCCreature::IsHostileTo.

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class ScriptBackend {
public:
    int ForScript_IsObjectHostile(void* attr, int otherId);
};

class CClientExoApp {
public:
    int pad0[0x1B0 / 4];
    ScriptBackend* scriptBackend;
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[4 / 4];
    SmartData::Attribute attribute;
    int IsHostileTo(int otherId);
};

// FUNCTION: 0x006A2B80
int CCCreature::IsHostileTo(int otherId)
{
    ScriptBackend* backend = g_clientExoApp->scriptBackend;
    int result = 0;
    if (backend != 0)
    {
        void* attr = attribute.Get();
        result = backend->ForScript_IsObjectHostile(attr, otherId);
    }
    return result;
}
