#include "GFile.h"  // verified class header (tools/adopt.py)
class GBufferedFile {
public:
    virtual void Close();
    int pad04[3];
    GFile* unk10;
    void* unk14;
    int unk18;
protected:
    void FlushBuffer();
};
// FUNCTION: 0x0041C2C0
void GBufferedFile::Close() {
    switch (unk18) {
    case 1: unk18 = 0; break;
    case 2: FlushBuffer(); break;
    }
    return unk10->v18();
}
