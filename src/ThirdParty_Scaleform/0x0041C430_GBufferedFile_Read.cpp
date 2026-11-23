#include "GRefCountBase.h"
#include <string.h>
// The standalone and delegated headers describe the same base with different slot signatures.
namespace standalone {
#include "GFile.h"  // verified class header (tools/adopt.py)
}
#include "GDelegatedFile.h"  // verified class header (tools/adopt.py)

#pragma pack(push, 4)
class GBufferedFile : public GDelegatedFile {
public:
    virtual int vfunction11(void* dest, void* size);

protected:
    enum BufferModeType { Mode0, Mode1, Mode2 };
    bool SetBufferMode(BufferModeType mode);
    void LoadBuffer();

    unsigned char* unk14;
    BufferModeType unk18;
    int unk1C;
    int unk20;
    int unk24;
    unsigned __int64 unk28;
};
#pragma pack(pop)

// FUNCTION: 0x0041C430
int GBufferedFile::vfunction11(void* dest, void* size) {
    unsigned char* data = static_cast<unsigned char*>(dest);
    int count = reinterpret_cast<int>(size);
    if (unk18 != Mode1 && !SetBufferMode(Mode1)) {
        int bytesRead = unk10->vfunction11(data, reinterpret_cast<void*>(count));
        if (bytesRead > 0)
            unk28 += bytesRead;
        return bytesRead;
    }

    int available = unk20 - unk1C;
    if (available >= count) {
        memcpy(data, unk14 + unk1C, count);
        unk1C += count;
        return count;
    }

    memcpy(data, unk14 + unk1C, available);
    count -= available;
    data += available;
    unk1C = unk20;

    if (count > 0x1000) {
        int bytesRead = unk10->vfunction11(data, reinterpret_cast<void*>(count));
        if (bytesRead > 0) {
            unk28 += bytesRead;
            unk20 = 0;
            unk1C = 0;
        }
        return available + (bytesRead == -1 ? 0 : bytesRead);
    }

    LoadBuffer();
    int refilled = unk20 - unk1C;
    if (refilled < count)
        count = refilled;
    memcpy(data, unk14 + unk1C, count);
    unk1C += count;
    return available + count;
}

