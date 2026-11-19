class CRules {
public:
    bool GetInt(int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class ScriptBackend {
public:
    static int GetAbilityType(unsigned int ability, int hint);
};

// FUNCTION: 0x00719990
int ScriptBackend::GetAbilityType(unsigned int ability, int hint)
{
    int value = hint;
    if (value == 0) {
        if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &value)) {
            value = 0;
        }
    }
    return value;
}
