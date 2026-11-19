class CRules {
public:
    unsigned char GetInt(int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class CItem {
public:
    int pad0[9];
    unsigned short baseItemRow;   // +0x24
    unsigned int GetEquippableSlots();
};

// FUNCTION: 0x00A66440
unsigned int CItem::GetEquippableSlots()
{
    int out;
    unsigned char ok = g_rules->GetInt(6, baseItemRow, 0xd5b0ae22, &out);
    return ok == 1 ? (unsigned int)out : 0;
}
