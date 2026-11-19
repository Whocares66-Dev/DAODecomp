// Candidate for 0x007F62F0 LookAt::EnsureConfigsLoaded.

struct C2DASource;

struct GdaStore {
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    char pad0[4];
    GdaStore* gdaStore;
};

extern CRules* g_rules;

struct LookAt {
    struct PartConfig {
        char pad0[0x34];
        void Load(C2DASource* gdaTable, unsigned int rowId);
    };

    static unsigned char s_configsLoaded;
    static PartConfig s_partConfigs[3];

    static void ComputeLimitsInDegrees();
    static void EnsureConfigsLoaded();
};

// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0) {
        C2DASource* gdaTable = g_rules->gdaStore->FindTable(0xe5);
        if (gdaTable != 0) {
            unsigned int rowId = 0;
            PartConfig* cfg = s_partConfigs;
            int remaining = 3;
            do {
                cfg->Load(gdaTable, rowId);
                rowId = rowId + 1;
                cfg = cfg + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
        return;
    }
    return;
}
