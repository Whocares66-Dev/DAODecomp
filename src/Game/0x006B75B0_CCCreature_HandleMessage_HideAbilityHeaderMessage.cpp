// Candidate for 0x006B75B0 CCCreature::HandleMessage_HideAbilityHeaderMessage.

#include "SmartData/ObserverNotification.h"
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};


template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* value);
    ~Attribute();
    int pad0[4];
};
}

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttr;

class AbilityHeader;

namespace std {
template<class T>
class vector {
public:
    void push_back(void* v);
};
}

class MinimizedAbilityHeaderList {
public:
    int IndexOf(void* entry);
};

class Stub {
public:
    int pad0[7];
    void* GetAddress_0xC();
};

class CCCreature {
public:
    char pad0[0x70c];
    Stub minimizedSkillHeaders;    // 0x70C
    Stub minimizedTalentHeaders;   // 0x728
    bool HandleMessage_HideAbilityHeaderMessage(int msg);
};

// FUNCTION: 0x006B75B0
bool CCCreature::HandleMessage_HideAbilityHeaderMessage(int msg)
{
    if (*(unsigned char*)(msg + 6) == 3)
    {
        ShortAttr attr((void*)(msg + 4));
        void* list = minimizedSkillHeaders.GetAddress_0xC();
        if (((MinimizedAbilityHeaderList*)list)->IndexOf(&attr) == -1)
        {
            ((std::vector<AbilityHeader>*)list)->push_back(&attr);
        }
    }
    else
    {
        ShortAttr attr((void*)(msg + 4));
        void* list = minimizedTalentHeaders.GetAddress_0xC();
        if (((MinimizedAbilityHeaderList*)list)->IndexOf(&attr) == -1)
        {
            ((std::vector<AbilityHeader>*)list)->push_back(&attr);
        }
    }
    return true;
}
