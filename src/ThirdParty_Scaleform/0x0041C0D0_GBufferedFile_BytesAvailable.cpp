#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual int BytesAvailable();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
};
// FUNCTION: 0x0041C0D0
int GBufferedFile::BytesAvailable() {
    // GFile::v12 is the BytesAvailable slot; its header return type is still void.
    typedef int (__thiscall *BytesAvailableMethod)(GFile*);
    int n = reinterpret_cast<BytesAvailableMethod>((*reinterpret_cast<void***>(unk10))[12])(unk10);
    switch (unk18) {
    case 1: n += unk20 - unk1C; break;
    case 2: n -= unk1C; if (n < 0) n = 0; break;
    }
    return n;
}

