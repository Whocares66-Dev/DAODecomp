#include "GFxStream.h"  // verified class header (tools/adopt.py)
class GMemory { public: static void __stdcall Free(void*); };
struct Stub;
void FUN_00910540(Stub*, const char*, ...);
struct GFxStreamOperations : GFxStream { bool FUN_00915C40(int); };
struct FUN_00916630_Stream {
    char pad0[0x15]; unsigned char unk15; char pad16[0x12];
    int unk28, unk2C, unk30; unsigned char* unk34;
    unsigned FUN_00915F70(int);
    void FUN_00915D20();
    __forceinline unsigned Read32() {
        int avail = unk2C - unk28;
        unk15 = 0;
        if (avail < 4) ((GFxStreamOperations*)this)->FUN_00915C40(4);
        unsigned val = (unsigned)unk34[unk28] | ((unsigned)unk34[unk28 + 1] << 8) | ((unsigned)unk34[unk28 + 2] << 16) | ((unsigned)unk34[unk28 + 3] << 24);
        unk28 += 4;
        return val;
    }
    __forceinline unsigned short Read16() {
        int avail = unk2C - unk28;
        unk15 = 0;
        if (avail < 2) ((GFxStreamOperations*)this)->FUN_00915C40(2);
        unsigned short val = unk34[unk28] | (unk34[unk28 + 1] << 8);
        unk28 += 2;
        return val;
    }
    __forceinline unsigned char Read8() {
        int avail = unk2C - unk28;
        unk15 = 0;
        if (avail < 1) FUN_00915D20();
        int pos = unk28;
        unsigned char val = unk34[pos];
        unk28 = pos + 1;
        return val;
    }
};
struct EnvelopeEntry { unsigned value; unsigned short a, b; };
struct EnvelopeArray { EnvelopeEntry* entries; unsigned size, capacity; void FUN_0096F340(unsigned); };
struct SoundInfo {
    bool flag0, flag1, hasEnvelope, hasLoops, hasOutPoint, hasInPoint;
    unsigned inPoint, outPoint;
    unsigned short loopCount;
    EnvelopeEntry* entries;
    unsigned size, capacity;
};
// Reads sound flags and optional points, loops and envelope from a stream.
// FUNCTION: 0x0096F470
void __fastcall FUN_0096F470(SoundInfo* self, void*, FUN_00916630_Stream* stream) {
    self->loopCount = 0;
    self->outPoint = 0;
    self->inPoint = 0;
    stream->FUN_00915F70(2);
    self->flag1 = stream->FUN_00915F70(1) != 0;
    self->flag0 = stream->FUN_00915F70(1) != 0;
    self->hasEnvelope = stream->FUN_00915F70(1) != 0;
    self->hasLoops = stream->FUN_00915F70(1) != 0;
    self->hasOutPoint = stream->FUN_00915F70(1) != 0;
    self->hasInPoint = stream->FUN_00915F70(1) != 0;
    if (self->hasInPoint) self->inPoint = stream->Read32();
    if (self->hasOutPoint) self->outPoint = stream->Read32();
    if (self->hasLoops) self->loopCount = stream->Read16();
    if (self->hasEnvelope) {
        unsigned count = stream->Read8();
        ((EnvelopeArray*)&self->entries)->FUN_0096F340(count);
        for (int i = 0; i < (int)count; ++i) {
            self->entries[i].value = stream->Read32();
            self->entries[i].a = stream->Read16();
            self->entries[i].b = stream->Read16();
        }
    } else {
        unsigned flags = self->capacity;
        unsigned capacity = flags & 0x3fffffff;
        self->size = 0;
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= 0) && !(mode & 1)) {
            self->capacity = flags & 0xc0000000;
            if (self->entries) GMemory::Free(self->entries);
            self->entries = 0;
        }
    }
    FUN_00910540((Stub*)stream,"  HasEnvelope = %d\n", self->hasEnvelope);
    FUN_00910540((Stub*)stream,"  HasLoops = %d\n", self->hasLoops);
    FUN_00910540((Stub*)stream,"  HasOutPoint = %d\n", self->hasOutPoint);
    FUN_00910540((Stub*)stream,"  HasInPoint = %d\n", self->hasInPoint);
    FUN_00910540((Stub*)stream,"  InPoint = %d\n", self->inPoint);
    FUN_00910540((Stub*)stream,"  OutPoint = %d\n", self->outPoint);
    FUN_00910540((Stub*)stream,"  LoopCount = %d\n", self->loopCount);
    FUN_00910540((Stub*)stream,"  envelope size = %d\n", self->size);
}
