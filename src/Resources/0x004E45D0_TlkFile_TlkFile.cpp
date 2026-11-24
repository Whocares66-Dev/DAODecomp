#include "ECBase/ECString.h"
// Candidate for 0x004E45D0 TlkFile::TlkFile.



class TlkFile {
public:
    int unk0;
    int unk4;
    ECBase::ECString fileName;
    TlkFile(ECBase::ECString name, int extra);
};

// FUNCTION: 0x004E45D0
TlkFile::TlkFile(ECBase::ECString name, int extra) : unk0(0), unk4(0)
{
    fileName = name;
}
