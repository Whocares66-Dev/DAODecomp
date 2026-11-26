#include "CastRecord.h"  // verified class header (tools/adopt.py)


class CastRecordHolder {
public:
    int pad0[2];
    CastRecord* unk8;
    CastRecord* Get();
};

// FUNCTION: 0x006972A0
CastRecord* CastRecordHolder::Get()
{
    if (unk8 == 0) {
        unk8 = new CastRecord();
    }
    return unk8;
}
