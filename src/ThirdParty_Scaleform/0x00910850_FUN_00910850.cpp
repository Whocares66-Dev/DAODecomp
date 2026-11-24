#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
// The loader header has independent legacy declarations of the common bases.
#include "GFxLoaderTask.h"
#include "GFxLoadProcess.h"
#include "GFxStream.h"
#include "gfx/GImage.h"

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
class GFxLoadProcessOperations : public GFxLoadProcess {
public:
    void FUN_0091ED20(Id, GImage*);
};
void __cdecl FUN_009105E0(char*, const char*, ...);
void __cdecl FUN_00910580(char*, const char*, ...);

// Reads a JPEG image for a DefineBitsJPEG2 tag and registers it by character ID.
// FUNCTION: 0x00910850
void __stdcall GFx_DefineBitsJpeg2Loader(GFxLoadProcess* loader, int unused) {
    GFxStream* s = (GFxStream*)loader->unk310;
    if (!s) s = (GFxStream*)&loader->stream;
    unsigned short id = s->ReadU16();

    s = (GFxStream*)loader->unk310;
    if (!s) s = (GFxStream*)&loader->stream;
    FUN_009105E0((char*)static_cast<GFxLogBase<GFxLoadProcess>*>(loader), "  GFx_DefineBitsJpeg2Loader: charid = %d pos = 0x%x\n",
                 id, s->Tell());

    GFxJpegSupport* jpeg = ((LoaderState*)loader->loadStates.p)->jpeg;
    GImage* image = 0;
    if (!jpeg) {
        FUN_00910580((char*)static_cast<GFxLogBase<GFxLoadProcess>*>(loader), "Error: Jpeg system is not installed - can't load jpeg image data\n");
    } else {
        s = (GFxStream*)loader->unk310;
        if (!s) s = (GFxStream*)&loader->stream;
        GFile* data = s->GetUnderlyingFile();
        ReadJPEG* table = *(ReadJPEG**)jpeg;
        image = table[3](jpeg, data);
    }

    ((GFxLoadProcessOperations*)loader)->FUN_0091ED20(id, image);
    if (image) image->Release();
}
