class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

namespace Items {
__declspec(noinline) unsigned int __cdecl SlotToMask(unsigned int slot) {
    if (slot < 0x14) {
        return 1u << slot;
    }
    return 0xff;
}
}

class CItem {
public:
    int pad0[9];
    unsigned short baseItemRow;   // +0x24
    unsigned int GetEquippableSlots();
    bool IsHeavyOneHanded();
};

// FUNCTION: 0x00A664E0
bool CItem::IsHeavyOneHanded()
{
    bool result = false;
    unsigned int a = Items::SlotToMask(1);
    unsigned int b = Items::SlotToMask(0);
    if (GetEquippableSlots() == (a | b)) {
        int local = 0;
        unsigned short row = baseItemRow;
        if (g_rules->GetInt(6, row, 0x89de51f1, &local)) {
            result = local != 0;
        }
    }
    return result;
}
