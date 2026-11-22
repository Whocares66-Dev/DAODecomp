#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    unsigned __int64 unk28;
protected:
    void LoadBuffer();
};
#pragma pack(pop)
// FUNCTION: 0x0041BF00
void GBufferedFile::LoadBuffer() {
    if (unk18 == 1) {
        int n = reinterpret_cast<int (__thiscall *)(GFile*, void*, int)>((*reinterpret_cast<void***>(unk10))[10])(unk10, unk14, 0x1ff8);
        unk1C = 0;
        n &= (n < 0) - 1;
        unk28 += (unsigned)n;
        unk20 = n;
    }
}



