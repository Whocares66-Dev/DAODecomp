#include "ECBase/ECString.h"

unsigned int Crc32Wide(void* data, int length);

class MemberTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Register(unsigned int crc, void* attr);
    virtual void Slot4();
    virtual void Get(ECBase::ECString* name, unsigned int crc);
};

class CCCreatureStats {
public:
    char pad0[0x1c];
    MemberTable memberTable;
    char pad1[0x6c - 0x20];
    int classHasMana[4];
    int className[13];
    int race[4];
    int raceName[13];

    void RegisterAttributes();
};

// The original hashes each member name through a reference to the caller's temporary: an inline helper
// called with a literal (AGENTS.md string rules; a named local would get a /GS buffer cookie).
static __forceinline void RegisterNamedMember(MemberTable* table, const ECBase::ECString& name, void* attr)
{
    unsigned int crc = Crc32Wide((void*)name.c_str(), name.size());
    table->Register(crc, attr);
    table->Get((ECBase::ECString*)&name, crc);
}

// FUNCTION: 0x0071A940
void CCCreatureStats::RegisterAttributes() {
    RegisterNamedMember(&memberTable, L"ClassHasMana", &classHasMana);
    RegisterNamedMember(&memberTable, L"ClassName", &className);
    RegisterNamedMember(&memberTable, L"RaceName", &raceName);
    RegisterNamedMember(&memberTable, L"Race", &race);
}
