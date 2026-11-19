class CRules {
public:
    bool GetInt(int table, unsigned int row, unsigned int column, int *out);
};

extern CRules* g_rules;

class GdaTables {
public:
    static int GetAnimState(int animId);
};

// FUNCTION: 0x005CA710
int GdaTables::GetAnimState(int animId)
{
    int local;
    bool ok = g_rules->GetInt(0, animId, 0xe991bd51, &local);
    unsigned char b = (unsigned char)ok;
    if (b == 1) {
        return local;
    }
    return -1;
}
