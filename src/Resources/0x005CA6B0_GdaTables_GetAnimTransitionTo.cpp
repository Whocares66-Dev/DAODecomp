class CRules {
public:
    bool GetInt(int table, unsigned int row, unsigned int column, int *out);
};

extern CRules* g_rules;

class GdaTables {
public:
    static int GetAnimTransitionTo(unsigned int animId);
};

// FUNCTION: 0x005CA6B0
int GdaTables::GetAnimTransitionTo(unsigned int animId)
{
    int local;
    if (g_rules != 0) {
        bool ok = g_rules->GetInt(0, animId, 0xffc372e7, &local);
        if (ok == 1) {
            return local;
        }
    }
    return 0;
}
