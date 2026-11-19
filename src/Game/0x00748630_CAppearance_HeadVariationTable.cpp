class C2DASource;

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    char pad0[4];
    GdaStore* gdaStore;                    // +0x04
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;         // +0x58
    C2DASource* HeadVariationTable(unsigned char part);
};

// FUNCTION: 0x00748630
C2DASource* CAppearance::HeadVariationTable(unsigned char part)
{
    unsigned int table;
    C2DASource* result = 0;
    if (part < 6) {
        unsigned int column = 0;
        switch (part) {
        case 0:
            column = 0x72a9cf04;
            break;
        case 1:
            column = 0x8a324c1;
            break;
        case 2:
            column = 0x513675a5;
            break;
        case 3:
            column = 0x74296f4f;
            break;
        }
        unsigned short type = appearanceType;
        if (g_rules->GetInt(2, type, column, (int*)&table)) {
            GdaStore* store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    }
    return result;
}
