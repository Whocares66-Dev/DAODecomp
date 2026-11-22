struct GFile;
struct GImage {
    struct RefCountOps {
        void* unk0;
        void (__fastcall *release)(GImage*, int);
    };
    char pad0[8];
    RefCountOps* unk8;
};

class GFxJpegSupport;
typedef GImage* (__thiscall *ReadJPEG)(GFxJpegSupport*, GFile*);

struct GFxStream {
    char pad0[0x10];
    GFile* file;
    char pad14;
    unsigned char unk15;
    char pad16[0x12];
    int pos, end, filePos;
    unsigned char* buffer;
    bool FUN_00915C40(int);
    void FUN_00915D30();
};

struct LoaderState {
    char pad0[0x2c];
    GFxJpegSupport* jpeg;
};

struct Id {
    unsigned value;
    Id(unsigned id) : value(id) {}
    Id(const Id& other) : value(other.value) {}
};

struct GFxLoadProcess {
    char pad0[0x18];
    LoaderState* state;
    char log[0x14];
    GFxStream stream;
    char pad68[0x310 - 0x68];
    GFxStream* active;
    void FUN_0091ED20(Id, GImage*);
};

void __cdecl FUN_009105E0(char*, const char*, ...);
void __cdecl FUN_00910580(char*, const char*, ...);

// Reads a JPEG image for a DefineBitsJPEG2 tag and registers it by character ID.
// FUNCTION: 0x00910850
void __stdcall GFx_DefineBitsJpeg2Loader(GFxLoadProcess* loader, int unused) {
    GFxStream* s = loader->active;
    if (!s) s = &loader->stream;
    s->unk15 = 0;
    if (s->end - s->pos < 2) s->FUN_00915C40(2);
    unsigned pos = s->pos;
    const unsigned char* buffer = s->buffer;
    const unsigned char* p = buffer + pos;
    pos += 2;
    unsigned short id = (p[1] << 8) | p[0];
    s->pos = pos;

    s = loader->active;
    if (!s) s = &loader->stream;
    FUN_009105E0(loader->log, "  GFx_DefineBitsJpeg2Loader: charid = %d pos = 0x%x\n",
                 id, s->filePos - s->end + s->pos);

    GFxJpegSupport* jpeg = loader->state->jpeg;
    GImage* image = 0;
    if (!jpeg) {
        FUN_00910580(loader->log, "Error: Jpeg system is not installed - can't load jpeg image data\n");
    } else {
        s = loader->active;
        if (!s) s = &loader->stream;
        s->FUN_00915D30();
        GFile* data = s->file;
        ReadJPEG* table = *(ReadJPEG**)jpeg;
        image = table[3](jpeg, data);
    }

    loader->FUN_0091ED20(id, image);
    if (image) image->unk8->release(image, 0);
}
