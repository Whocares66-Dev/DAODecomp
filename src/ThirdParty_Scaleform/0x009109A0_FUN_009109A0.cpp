#include <new>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }

class GFxMorphCharacterDef : public GFxResource { public: GFxMorphCharacterDef() throw(); void FUN_0095D310(void*, int, int); char pad[0xe4]; };
struct Key { unsigned value; Key(unsigned v): value(v) {} Key(const Key& k): value(k.value) {} };
class ResourceTableOwner { public: void FUN_0091BB70(Key, GFxResource*); };
class Stream { public: char pad[0x15]; char unk15; char pad16[0x12]; int unk28; int unk2C; char pad30[4]; unsigned char* unk34; void FUN_00915C40(int); };
struct Loader { char pad[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; int unk2C; Stream stream; char pad68[0x27c]; int unk2E4; char pad2E8[0x28]; Stream* unk310; };
void FUN_009105E0(char*, const char*, int);
// Reads a morph shape identifier, constructs its resource, and registers it.
// FUNCTION: 0x009109A0
void __stdcall FUN_009109A0(Loader* loader, int arg) {
    Stream* stream = loader->unk310;
    if (!stream) stream = &loader->stream;
    stream->unk15 = 0;
    if (stream->unk2C - stream->unk28 < 2) stream->FUN_00915C40(2);
    unsigned char* base = stream->unk34;
    int pos = stream->unk28;
    unsigned char* p = base + pos;
    pos += 2;
    unsigned short id = p[0] | (p[1] << 8);
    stream->unk28 = pos;
    FUN_009105E0(loader->unk1C, "  ShapeMorphLoader: id = %d\n", id);
    void* mem = GMemory::Alloc(0xe4);
    GFxMorphCharacterDef* shape = mem ? new(mem) GFxMorphCharacterDef() : 0;
    shape->FUN_0095D310(loader, arg, 1);
    if (!loader->unk2E4) { Key key(id); loader->unk28->FUN_0091BB70(key, shape); }
    if (shape) shape->Release();
}



