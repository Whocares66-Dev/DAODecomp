class CRules {
public:
    unsigned char GetInt(int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class CItem {
public:
    int pad0[9];
    unsigned short baseItemRow;   // +0x24
    int* GetInventorySize(int* out);
};

// FUNCTION: 0x00A66570
int* CItem::GetInventorySize(int* out)
{
    out[0] = -1;
    out[1] = -1;
    g_rules->GetInt(6, baseItemRow, 0xabc4b477, &out[0]);
    g_rules->GetInt(6, baseItemRow, 0xdc0f6a8a, &out[1]);
    return out;
}
