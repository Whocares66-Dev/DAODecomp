namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wchar_t* s);
    char pad[0x18];
};
}

class CCCombatData {
public:
    static int s_weaponSetNone;
};

extern wchar_t DAT_00c38c08[];
extern wchar_t DAT_00c38c24[];

class CombatTreeSetRecord {
public:
    CombatTreeSetRecord();
    int weaponSet;
    std::wstring name;
    int unk1C;
    std::wstring desc;
};

// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone;
    name = DAT_00c38c08;
    desc = DAT_00c38c24;
}
