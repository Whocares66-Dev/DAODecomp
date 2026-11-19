// Candidate for 0x007268E0 SmartData::IndexedPointerMemberLookup::GetMemberId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend
{
public:
    int ForScript_StringToInt();
};

namespace SmartData
{
    class IndexedPointerMemberLookup
    {
    public:
        int GetMemberId(void* name);
    };
}

// FUNCTION: 0x007268E0
int SmartData::IndexedPointerMemberLookup::GetMemberId(void* name)
{
    return ((ScriptBackend*)name)->ForScript_StringToInt();
}
