#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual bool Flush();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18, unk1C, unk20;
    enum BufferModeType { Mode0, Mode1, Mode2 };
    void FlushBuffer();
    bool SetBufferMode(BufferModeType mode);
};
// FUNCTION: 0x0041C330
bool GBufferedFile::SetBufferMode(BufferModeType mode) {
    if (!unk14) return false;
    if (mode != unk18) FlushBuffer();
    // GFile::v3 is declared void; this caller consumes the slot's boolean result.
    if (mode == Mode2 && (!unk10 || !(reinterpret_cast<bool (__thiscall**)(GFile*)>(*reinterpret_cast<void***>(unk10))[3])(unk10))) return false;
    unk18 = mode;
    unk1C = 0;
    unk20 = 0;
    return true;
}
