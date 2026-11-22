#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual __int64 LTell();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    unsigned unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
#pragma pack(pop)
// FUNCTION: 0x0041BF80
__int64 GBufferedFile::LTell() {
    if (unk18 == 1)
        return unk28 + ((unsigned __int64)unk1C - unk20);
    // GFile::v5 is the LTell slot; its header declaration has a void return.
    typedef __int64 (__thiscall *LTellMethod)(GFile*);
    __int64 pos = (*reinterpret_cast<LTellMethod**>(unk10))[5](unk10);
    if (pos != -1) {
        switch (unk18) {
        case 1: pos -= (unsigned)(unk20 - unk1C); break;
        case 2: pos += unk1C; break;
        }
    }
    return pos;
}
