// Candidate for 0x00651A90 CCObject::SetEventScript.

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

class CCObject {
public:
    int pad0[0x9B];
    std::wstring eventScriptName;
    unsigned char eventScriptSet;
    void SetEventScript(void* name);
};

// FUNCTION: 0x00651A90
void CCObject::SetEventScript(void* name)
{
    eventScriptName = *(std::wstring*)name;
    eventScriptSet = 1;
}
