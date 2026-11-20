// Fills a range of 16-byte FeslBuffer entries from a source range; *out is the write cursor.
namespace Physics {
class MemoryReadStream {
public:
    void vfunction8(const void* p);
};
}

struct FeslBuffer {
    int unk0;
    int unk4;
    int unk8;
    Physics::MemoryReadStream stream;
    void FUN_00433270(const char* first, const char* last);
};

struct FeslSource {
    const char* first;
    const char* last;
    int unk8;
    int unk12;
};

// FUNCTION: 0x00438AC0
FeslBuffer** FUN_00438AC0(FeslBuffer** out, const FeslSource* first, const FeslSource* last, FeslBuffer* value)
{
    *out = value;
    for (const FeslSource* e = first; e != last; ++e) {
        FeslBuffer* b = *out;
        if (b != 0) {
            b->unk0 = 0;
            b->unk4 = 0;
            b->unk8 = 0;
            b->stream.vfunction8(&e->unk12);
            b->FUN_00433270(e->first, e->last);
        }
        *out = *out + 1;
    }
    return out;
}
