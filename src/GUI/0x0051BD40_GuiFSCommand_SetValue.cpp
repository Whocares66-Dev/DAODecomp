#include "ECBase/ECString.h"

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void SetValue28(const ECBase::ECString* value);
};
extern Attribute g_nullAttribute;

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const ECBase::ECString& name, int flags);
};
}

class GuiFSCommand {
public:
    static void SetValue(int unused, const char* text);
};

// FUNCTION: 0x0051BD40
void GuiFSCommand::SetValue(int unused, const char* text)
{
    ECBase::ECString s(text);
    unsigned pos = s.find(L' ', 0);
    ECBase::ECString name = s.CheckedSubstring(0, pos);
    ECBase::ECString value = s.CheckedSubstring(pos + 1, -1);
    SmartData::Attribute* attr = SmartData::TokenManager::Get()->Find(name, 0);
    if (attr != 0 && attr != &SmartData::g_nullAttribute)
        attr->SetValue28(&value);
}
