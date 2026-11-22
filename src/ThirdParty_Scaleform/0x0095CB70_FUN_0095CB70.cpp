inline void* __cdecl operator new(unsigned, void* p, int) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GMatrix2D { char data[24]; };
struct GColor {
    unsigned value;
    GColor() {}
    GColor(const GColor& c) : value(c.value) {}
};
struct ResourceEntry { int data[2]; };
struct RefHandle { int data[2]; RefHandle* Assign(const RefHandle&); };
struct ResourceKey {
    unsigned value;
    ResourceKey(unsigned v) : value(v) {}
    ResourceKey(const ResourceKey& r) : value(r.value) {}
};
struct ResourceTable { bool FUN_0091A880(ResourceEntry*, ResourceKey); };
struct GFxStream {
    char pad0[0x15];
    unsigned char unk15;
    char pad16[0x12];
    int pos, end;
    char pad30[4];
    unsigned char* data;

    void FUN_00915D20();
    bool FUN_00915C40(int);
    void FUN_009162E0(GMatrix2D*);
    void FUN_009166C0(unsigned char*);
    void FUN_00916700(GColor);

    __forceinline unsigned char ReadByte() {
        unk15 = 0;
        if (end - pos < 1)
            FUN_00915D20();
        return data[pos++];
    }

    __forceinline unsigned short ReadWord() {
        unk15 = 0;
        if (end - pos < 2)
            FUN_00915C40(2);
        unsigned short value = data[pos] | (data[pos + 1] << 8);
        pos += 2;
        return value;
    }
};

struct Reader {
    char pad0[0x28];
    ResourceTable* table;
    char pad2C[4];
    GFxStream stream;
    char pad68[0x310 - 0x30 - sizeof(GFxStream)];
    GFxStream* other;
};

struct Output {
    int data[2];
    void FUN_009CE1E0(Reader*, int);
};

struct GFxGradientData {
    virtual ~GFxGradientData() throw();
    unsigned magic1, magic2;
    char padC[8];
    Output* entries;
    float focal;
    GFxGradientData(unsigned char, unsigned short, unsigned char);
};

struct FillStyle {
    unsigned char type;
    char pad1[3];
    union { unsigned color; GFxGradientData* gradient; };
    RefHandle handle;
    GMatrix2D matrix;
};

void FUN_00910540(GFxStream*, const char*, ...);

// Reads the starting and ending fill styles for a morph shape.
// FUNCTION: 0x0095CB70
void __stdcall FUN_0095CB70(Reader* reader, int version, FillStyle* start, FillStyle* end) {
    GFxStream* stream;
    if (!reader->other)
        stream = &reader->stream;
    else
        stream = reader->other;

    unsigned char type = stream->ReadByte();
    start->type = type;
    end->type = type;
    FUN_00910540(stream, "morph fill style type = 0x%X\n", start->type);
    if (!start->type) {
        struct ColorPair { GColor start, end; } colors;
        stream->FUN_009166C0((unsigned char*)&colors.start);
        stream->FUN_009166C0((unsigned char*)&colors.end);
        start->color = colors.start.value;
        end->color = colors.end.value;
        FUN_00910540(stream, "morph fill style begin color: ");
        stream->FUN_00916700(colors.start);
        FUN_00910540(stream, "morph fill style end color: ");
        stream->FUN_00916700(colors.end);
        return;
    }

    if (start->type & 0x10) {
        stream->FUN_009162E0(&start->matrix);
        stream->FUN_009162E0(&end->matrix);
        unsigned char count = stream->ReadByte();
        struct { unsigned reserved; unsigned char linearRGB; } flags;
        flags.linearRGB = 0;
        if (version == 0x54 || start->type == 0x13) {
            if (count & 0x10)
                flags.linearRGB = 1;
            count &= 15;
        }

        void* storage = GMemory::Alloc(sizeof(GFxGradientData));
        GFxGradientData* gradient;
        if (storage) {
            ((GFxGradientData*)storage)->magic1 = 0x56471e89;
            ((GFxGradientData*)storage)->magic2 = 0x9fe1234a;
            gradient = new(storage, 0) GFxGradientData(start->type, count, flags.linearRGB);
        } else {
            gradient = 0;
        }
        start->gradient = gradient;

        storage = GMemory::Alloc(sizeof(GFxGradientData));
        if (storage) {
            ((GFxGradientData*)storage)->magic1 = 0x56471e89;
            ((GFxGradientData*)storage)->magic2 = 0x9fe1234a;
            gradient = new(storage, 0) GFxGradientData(end->type, count, flags.linearRGB);
        } else {
            gradient = 0;
        }
        end->gradient = gradient;

        if (!start->gradient || !end->gradient) {
            start->type = 0;
            end->type = 0;
            return;
        }
        for (unsigned i = 0; i < count; ++i) {
            start->gradient->entries[i].FUN_009CE1E0(reader, version);
            end->gradient->entries[i].FUN_009CE1E0(reader, version);
        }
        FUN_00910540(stream, "morph fsr: numGradients = %d\n", (unsigned)count);
        if (start->type == 0x13) {
            start->gradient->focal = (float)(short)stream->ReadWord() * 0.00390625;
            end->gradient->focal = (float)(short)stream->ReadWord() * 0.00390625;
        }
    } else if (start->type & 0x40) {
        unsigned id = stream->ReadWord();
        FUN_00910540(stream, "morph fsr BitmapChar = %d\n", id);
        reader->table->FUN_0091A880((ResourceEntry*)&start->handle, id);
        end->handle.Assign(start->handle);
        stream->FUN_009162E0(&start->matrix);
        stream->FUN_009162E0(&end->matrix);
    }
}
