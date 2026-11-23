#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GImage.h"
// The loader header has independent legacy declarations of the common bases.
#include "GFxLoaderTask.h"
namespace LoaderHeader {
#include "GFxLoadProcess.h"
}
using LoaderHeader::GFxLoadProcess;
#include "GFxStream.h"

struct GFile;
class GFxJpegSupport;
typedef GImage* (__thiscall *ReadJPEG)(GFxJpegSupport*, GFile*);

struct LoaderState {
    char pad0[0x2c];
    GFxJpegSupport* jpeg;
};
struct Id {
    unsigned value;
    Id(unsigned id) : value(id) {}
    Id(const Id& other) : value(other.value) {}
};

// Additional operations absent from the published partial interfaces.
class GFxStreamOperations : public GFxStream {
public:
    bool FUN_00915C40(int);
};
class GFxLoadProcessOperations : public GFxLoadProcess {
public:
    void FUN_0091ED20(Id, GImage*);
};
void __fastcall FUN_00915D30(int*);
void __cdecl FUN_009105E0(char*, const char*, ...);
void __cdecl FUN_00910580(char*, const char*, ...);

// Reads a JPEG image for a DefineBitsJPEG2 tag and registers it by character ID.
// FUNCTION: 0x00910850
void __stdcall GFx_DefineBitsJpeg2Loader(GFxLoadProcess* loader, int unused) {
    GFxStream* s = (GFxStream*)loader->unk310;
    if (!s) s = (GFxStream*)&loader->stream;
    ((unsigned char*)&s->unk14)[1] = 0;
    if (s->unk2C - s->unk28 < 2) ((GFxStreamOperations*)s)->FUN_00915C40(2);
    unsigned pos = s->unk28;
    const unsigned char* buffer = (const unsigned char*)s->unk34;
    const unsigned char* p = buffer + pos;
    pos += 2;
    unsigned short id = (p[1] << 8) | p[0];
    s->unk28 = pos;

    s = (GFxStream*)loader->unk310;
    if (!s) s = (GFxStream*)&loader->stream;
    FUN_009105E0((char*)static_cast<LoaderHeader::GFxLogBase<GFxLoadProcess>*>(loader), "  GFx_DefineBitsJpeg2Loader: charid = %d pos = 0x%x\n",
                 id, s->unk30 - s->unk2C + s->unk28);

    GFxJpegSupport* jpeg = ((LoaderState*)loader->loadStates.p)->jpeg;
    GImage* image = 0;
    if (!jpeg) {
        FUN_00910580((char*)static_cast<LoaderHeader::GFxLogBase<GFxLoadProcess>*>(loader), "Error: Jpeg system is not installed - can't load jpeg image data\n");
    } else {
        s = (GFxStream*)loader->unk310;
        if (!s) s = (GFxStream*)&loader->stream;
        FUN_00915D30((int*)s);
        GFile* data = (GFile*)s->unk10;
        ReadJPEG* table = *(ReadJPEG**)jpeg;
        image = table[3](jpeg, data);
    }

    ((GFxLoadProcessOperations*)loader)->FUN_0091ED20(id, image);
    if (image) image->referenceOps->release(image, 0);
}
