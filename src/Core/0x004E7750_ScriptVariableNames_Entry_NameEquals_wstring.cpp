// Candidate for 0x004E7750 ScriptVariableNames::Entry::NameEquals_wstring. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
    struct ECString {
        int chars[4];
        bool operator==(void* other);
    };
}

class ScriptVariableNames {
public:
    struct Entry {
        int unk0;
        int unk4;
        int unk8;
        ECBase::ECString name;
        bool NameEquals_wstring(void* other);
    };
};

// FUNCTION: 0x004E7750
bool ScriptVariableNames::Entry::NameEquals_wstring(void* other)
{
    return name == other;
}
