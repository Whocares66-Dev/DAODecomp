// Candidate for 0x004E7740 ScriptVariableNames::Entry::NameEquals_wcharptr. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
struct ECString {
    bool operator==(unsigned short *text) const;
};
}

namespace ScriptVariableNames {
struct Entry {
    char pad0[0xC];
    ECBase::ECString name;
    bool NameEquals_wcharptr(unsigned short *text) const;
};
}

// FUNCTION: 0x004E7740
bool ScriptVariableNames::Entry::NameEquals_wcharptr(unsigned short *text) const
{
    return name == text;
}
