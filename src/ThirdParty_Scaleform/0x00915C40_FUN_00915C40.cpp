#include <string.h>
#include "GFxStream.h"  // verified class header (tools/adopt.py)
#include "GFile.h"  // verified class header (tools/adopt.py)

typedef int (__thiscall *TellFile)(GFile*);
typedef int (__thiscall *ReadFileBytes)(GFile*, void*, int);

class BufferedGFxStream : public GFxStream {
public:
    bool FUN_00915C40(int requested);
};

// Compacts unread bytes, refills the buffer from the file and zero-fills a short read.
// FUNCTION: 0x00915C40
bool BufferedGFxStream::FUN_00915C40(int requested) {
    bool result;
    if (unk2C == 0 && unk10)
        unk30 = (*reinterpret_cast<TellFile**>(unk10))[4](reinterpret_cast<GFile*>(unk10));

    if (static_cast<unsigned>(unk28) < static_cast<unsigned>(unk2C)) {
        memmove(reinterpret_cast<char*>(unk34), reinterpret_cast<char*>(unk34) + unk28, unk2C - unk28);
        unk2C -= unk28;
        unk28 = 0;
    } else {
        unk2C = unk28 = 0;
    }

    if (unk10) {
        int available = unk38 - unk2C;
        int n = (*reinterpret_cast<ReadFileBytes**>(unk10))[10](reinterpret_cast<GFile*>(unk10), reinterpret_cast<char*>(unk34) + unk2C, available);
        if (n < available) {
            if (n > 0) {
                unk2C += n;
                unk30 += n;
            }
            memset(reinterpret_cast<char*>(unk34) + unk2C, 0, unk38 - unk2C);
        } else {
            unk2C += n;
            unk30 += n;
        }
        result = n >= requested;
    } else {
        unk34 = reinterpret_cast<int>(&unk3C);
        unk38 = 0x200;
        memset(&unk3C, 0, 0x200);
        unk30 += unk38;
        unk28 = 0;
        unk2C = unk38;
        result = false;
    }
    return result;
}



