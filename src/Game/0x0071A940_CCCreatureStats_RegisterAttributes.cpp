namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

class MemberTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Register(unsigned int crc, void* attr);
    virtual void Slot4();
    virtual void Get(std::wstring* name, unsigned int crc);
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

// FUNCTION: 0x0071A940
void CCCreatureStats::RegisterAttributes() {
    {
        std::wstring name(L"ClassHasMana");
        void* data = (void*)name.pad[1];
        MemberTable* table = &memberTable;
        if ((unsigned int)name.pad[6] < 8u) {
            data = (void*)&name.pad[1];
        }
        unsigned int crc = Crc32Wide(data, name.pad[5]);
        table->Register(crc, &classHasMana);
        table->Get(&name, crc);
    }
    {
        std::wstring name(L"ClassName");
        void* data = (void*)name.pad[1];
        if ((unsigned int)name.pad[6] < 8u) {
            data = (void*)&name.pad[1];
        }
        unsigned int crc = Crc32Wide(data, name.pad[5]);
        memberTable.Register(crc, &className);
        memberTable.Get(&name, crc);
    }
    {
        std::wstring name(L"RaceName");
        void* data = (void*)name.pad[1];
        if ((unsigned int)name.pad[6] < 8u) {
            data = (void*)&name.pad[1];
        }
        unsigned int crc = Crc32Wide(data, name.pad[5]);
        memberTable.Register(crc, &raceName);
        memberTable.Get(&name, crc);
    }
    {
        std::wstring name(L"Race");
        void* data = (void*)name.pad[1];
        if ((unsigned int)name.pad[6] < 8u) {
            data = (void*)&name.pad[1];
        }
        unsigned int crc = Crc32Wide(data, name.pad[5]);
        memberTable.Register(crc, &race);
        memberTable.Get(&name, crc);
    }
}
