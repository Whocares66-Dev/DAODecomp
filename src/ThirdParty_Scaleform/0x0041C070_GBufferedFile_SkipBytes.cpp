#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    __int64 unk28;
    int SkipBytes(int count);
};
#pragma pack(pop)

// FUNCTION: 0x0041C070
int GBufferedFile::SkipBytes(int count) {
    int skipped = 0;
    if (unk18 == 1) {
        skipped = unk20 - unk1C;
        if (skipped >= count)
            skipped = count;
        unk1C += skipped;
        count -= skipped;
    }
    if (count != 0) {
        // GFile::v11 is the SkipBytes slot; its header signature is still a placeholder.
        typedef int (__thiscall *SkipBytesCall)(GFile*, int);
        int n = reinterpret_cast<SkipBytesCall>((*reinterpret_cast<void***>(unk10))[11])(unk10, count);
        if (n != -1) {
            skipped += n;
            unk28 += n;
        } else if (skipped <= 0) {
            return -1;
        }
    }
    return skipped;
}
