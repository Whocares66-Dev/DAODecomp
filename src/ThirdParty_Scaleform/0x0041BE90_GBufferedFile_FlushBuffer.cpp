#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
protected:
    void FlushBuffer();
};
#pragma pack(pop)
// FUNCTION: 0x0041BE90
void GBufferedFile::FlushBuffer() {
    switch (unk18) {
    case 1:
        if (unk20 - unk1C > 0)
            unk28 = reinterpret_cast<__int64 (__thiscall **)(GFile*, __int64, int)>(*reinterpret_cast<void***>(unk10))[15](unk10, unk1C - unk20, 1);
        unk20 = 0;
        unk1C = 0;
        break;
    case 2:
        unk28 += reinterpret_cast<int (__thiscall **)(GFile*, const void*, int)>(*reinterpret_cast<void***>(unk10))[9](unk10, unk14, unk1C);
        unk1C = 0;
        break;
    }
}
