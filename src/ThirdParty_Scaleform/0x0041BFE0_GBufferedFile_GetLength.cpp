#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual int GetLength();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C;
};
// FUNCTION: 0x0041BFE0
int GBufferedFile::GetLength() {
    int length = (*reinterpret_cast<int (__thiscall***)(GFile*)>(unk10))[6](unk10);
    if (length != -1 && unk18 == 2) {
        int end = (*reinterpret_cast<int (__thiscall***)(GFile*)>(unk10))[4](unk10) + unk1C;
        if (end <= length) end = length;
        return end;
    }
    return length;
}
