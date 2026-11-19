class CRules {
public:
    bool GetInt(int table, unsigned int row, unsigned int column, int *out);
};

extern CRules* g_rules;

class GdaTables {
public:
    static int GetAnimReplacement(int animId);
};

// FUNCTION: 0x005CA6E0
int GdaTables::GetAnimReplacement(int animId)
{
    int local;
    bool ok = g_rules->GetInt(0, animId, 0xc47761f2, &local);
    unsigned char b = (unsigned char)ok;
    return (b == 1 ? local : 0);
}
