#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual __int64 LGetLength();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
    unsigned unk1C;
};
// GFile::v7 (LGetLength) and v5 (LTell) return 64-bit values here.
// The shared header currently declares those slots as void; retain their ABI.
// FUNCTION: 0x0041C020
__int64 GBufferedFile::LGetLength() {
    __int64 length = (*reinterpret_cast<__int64 (__thiscall ***)(GFile*)>(unk10))[7](unk10);
    if (length != -1 && unk18 == 2) {
        __int64 buffered = (*reinterpret_cast<__int64 (__thiscall ***)(GFile*)>(unk10))[5](unk10) + unk1C;
        if (buffered > length) length = buffered;
    }
    return length;
}

