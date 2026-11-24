#include "GFxStream.h"  // verified class header (tools/adopt.py)
void FUN_00910540(GFxStream*, const char*, ...);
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
void __fastcall FUN_0096F470(SoundInfo* self, void*, GFxStream* stream) {
    self->loopCount = 0;
    self->outPoint = 0;
    self->inPoint = 0;
    stream->ReadUInt(2);
    self->flag1 = stream->ReadUInt(1) != 0;
    self->flag0 = stream->ReadUInt(1) != 0;
    self->hasEnvelope = stream->ReadUInt(1) != 0;
    self->hasLoops = stream->ReadUInt(1) != 0;
    self->hasOutPoint = stream->ReadUInt(1) != 0;
    self->hasInPoint = stream->ReadUInt(1) != 0;
    if (self->hasInPoint) self->inPoint = stream->ReadU32();
    if (self->hasOutPoint) self->outPoint = stream->ReadU32();
    if (self->hasLoops) self->loopCount = stream->ReadU16();
    if (self->hasEnvelope) {
        unsigned count = stream->ReadU8();
        ((EnvelopeArray*)&self->entries)->FUN_0096F340(count);
        for (int i = 0; i < (int)count; ++i) {
            self->entries[i].value = stream->ReadU32();
            self->entries[i].a = stream->ReadU16();
            self->entries[i].b = stream->ReadU16();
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
    FUN_00910540(stream,"  HasEnvelope = %d\n", self->hasEnvelope);
    FUN_00910540(stream,"  HasLoops = %d\n", self->hasLoops);
    FUN_00910540(stream,"  HasOutPoint = %d\n", self->hasOutPoint);
    FUN_00910540(stream,"  HasInPoint = %d\n", self->hasInPoint);
    FUN_00910540(stream,"  InPoint = %d\n", self->inPoint);
    FUN_00910540(stream,"  OutPoint = %d\n", self->outPoint);
    FUN_00910540(stream,"  LoopCount = %d\n", self->loopCount);
    FUN_00910540(stream,"  envelope size = %d\n", self->size);
}
