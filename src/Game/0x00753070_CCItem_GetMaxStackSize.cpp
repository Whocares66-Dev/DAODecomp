// Candidate for 0x00753070 CCItem::GetMaxStackSize. Check: python tools/daocheck.py <this file>

class CRules {
public:
    bool GetInt(int table, unsigned int row, unsigned int column, int *out);
};

extern CRules* g_rules;

class CCItem {
public:
    int pad0[0x464 / 4];
    unsigned short baseItem;
    int GetMaxStackSize();
};

// FUNCTION: 0x00753070
int CCItem::GetMaxStackSize()
{
    int local = 0;
    g_rules->GetInt(6, baseItem, 0x39974122, &local);
    return local;
}
