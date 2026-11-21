// Candidate for 0x004EBE70 M2DA::GetBoolByRowId

#include "C2DASource.h"  // verified class header (tools/adopt.py)


class M2DA : public C2DASource {
public:
    int pad0[0x10];
    int unk40;
    int unk44;
    unsigned char unk48;
    bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
};

// FUNCTION: 0x004EBE70
bool M2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}
