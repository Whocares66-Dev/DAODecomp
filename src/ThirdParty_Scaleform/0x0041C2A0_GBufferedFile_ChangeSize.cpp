// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x0041BE90 ?FlushBuffer@GBufferedFile@@IAEXXZ cannot be right as a C++ source name because it is the MSVC decorated name for protected GBufferedFile::FlushBuffer; the correctly declared method yields 0 byte differences but the checker rejects its name. Score 4, reference at +0x4; public and protected declarations both rejected.
#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual bool ChangeSize(int);
protected:
    void FlushBuffer();
public:
    int pad04[3];
    GFile* unk10;
};
// FUNCTION: 0x0041C2A0
bool GBufferedFile::ChangeSize(int size) {
    FlushBuffer();
    // GFile::v16 is slot 0x40; its header signature is still incomplete.
    return (reinterpret_cast<bool (__thiscall**)(GFile*, int)>(*reinterpret_cast<void***>(unk10))[16])(unk10, size);
}



