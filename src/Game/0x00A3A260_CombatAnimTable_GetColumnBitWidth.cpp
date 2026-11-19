// Candidate for 0x00A3A260 CombatAnimTable::GetColumnBitWidth.
#include <math.h>

class GdaTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetRowCount();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetCell(int row, unsigned int column, unsigned int* value);
};

class CombatAnimTable {
public:
    static int __stdcall GetColumnBitWidth(unsigned int columnId, GdaTable* gdaTable);
};

// FUNCTION: 0x00A3A260
int __stdcall CombatAnimTable::GetColumnBitWidth(unsigned int columnId, GdaTable* gdaTable)
{
    unsigned int bits = 0;
    for (int row = 0; row < gdaTable->GetRowCount(); ++row) {
        unsigned int value;
        if (gdaTable->GetCell(row, columnId, &value))
            bits |= value;
    }
    int signedBits = (int)bits;
    return (int)(log((double)signedBits) / log(2.0)) + 1;
}
