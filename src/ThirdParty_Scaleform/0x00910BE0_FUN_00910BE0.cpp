extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Stream {
    char pad0[0x15]; char unk15; char pad16[0x12];
    int unk28, unk2C, unk30; unsigned char* unk34;
    void FUN_00915C40(int);
};
struct Resource { void FUN_009649E0(Stream*, int); };
struct ResourceId { unsigned value; ResourceId(unsigned v) : value(v) {} };
struct ScaleformObject { Resource* lookup(ResourceId); };
struct Loader { char pad0[0x1c]; char unk1C[0xc]; ScaleformObject* unk28; int unk2C; Stream unk30; char pad68[0x2a8]; Stream* unk310; };
void FUN_00910580(char*, const char*, ...);
// Reads a font resource ID and loads its font information when found.
// FUNCTION: 0x00910BE0
void __stdcall FUN_00910BE0(Loader* loader, int* arg) {
    Stream* stream = loader->unk310;
    if (!stream) stream = &loader->unk30;
    stream->unk15 = 0;
    if (stream->unk2C - stream->unk28 < 2) stream->FUN_00915C40(2);
    int pos = stream->unk28;
    unsigned short id = (stream->unk34[pos+1] << 8) | stream->unk34[pos];
    stream->unk28 = pos + 2;
    unsigned key = id;
    _ReadWriteBarrier();
    Resource* resource = loader->unk28->lookup(key);
    if (resource) {
        stream = loader->unk310;
        if (!stream) stream = &loader->unk30;
        resource->FUN_009649E0(stream, *arg);
    } else {
        FUN_00910580(loader->unk1C, "GFx_DefineFontInfoLoader: can't find GFxFontResource w/ id %d\n", key);
    }
}
