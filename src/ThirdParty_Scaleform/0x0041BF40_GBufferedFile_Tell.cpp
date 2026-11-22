#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual int Tell();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
#pragma pack(pop)
// FUNCTION: 0x0041BF40
int GBufferedFile::Tell() {
    if (unk18 == 1)
        return (int)unk28 - unk20 + unk1C;
    // GFile::v4 is the Tell slot; its opaque declaration omits the integer result.
    typedef int (__thiscall *TellMethod)(GFile*);
    int pos = (*reinterpret_cast<TellMethod**>(unk10))[4](unk10);
    if (pos != -1) {
        switch (unk18) {
        case 1: pos += unk1C - unk20; break;
        case 2: pos += unk1C; break;
        }
    }
    return pos;
}
