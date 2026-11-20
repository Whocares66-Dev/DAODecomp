void* operator_new(unsigned int size);
void operator_delete(void* p);
namespace Stub {
void NoOp(int x);
}
namespace Compression {
bool ZlibUncompress(void* source, unsigned int sourceLength, void* dest, unsigned int* destLength);
}

namespace ECResMan {
struct RIMSource {
    int pad0[0xe8 / 4];
    void* ptrE8;
    void* ptrEC;
    int pad1[(0x104 - 0xf0) / 4];
    unsigned int unk104;
    unsigned int unpackedSize;
    unsigned char unk10C;
    bool Inflate();
};
}

// FUNCTION: 0x004CC370
bool ECResMan::RIMSource::Inflate()
{
    unsigned int size = unpackedSize;
    unsigned int* destLength = &unpackedSize;
    bool ok = true;
    if (size == 0) {
        ptrE8 = ptrEC;
    } else {
    void* dest;
    if ((unk10C & 0x10) == 0) {
        dest = operator_new(size);
    } else {
        Stub::NoOp(3);
        dest = operator_new(*destLength);
        Stub::NoOp(3);
    }
    if (dest != 0) {
        if (Compression::ZlibUncompress(ptrEC, unk104, dest, destLength)) {
            ptrE8 = dest;
        } else {
            operator_delete(dest);
            ok = false;
        }
    } else {
        ok = false;
    }
    operator_delete(ptrEC);
    }
    ptrEC = 0;
    return ok;
}
