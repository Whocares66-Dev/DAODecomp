class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct GFxStream {
    char pad0[0x38];
    int FUN_00915D70(char* destination, unsigned size);
};

struct GFxLoadProcess {
    char pad0[0x30];
    GFxStream stream;
    char pad68[0x310 - 0x68];
    GFxStream* alternateStream;

    __forceinline GFxStream* GetStream() {
        if (!alternateStream)
            return &stream;
        return alternateStream;
    }
};

struct Tag {
    unsigned pad0[2];
    unsigned size;
};

void FUN_00910540(GFxStream* stream, const char* format, ...);
void FUN_0090CDB0(GFxStream* stream, const char* format, ...);

template<class T> struct GPodVector {
    unsigned size;
    unsigned capacity;
    T* data;

    __forceinline void ClearAndReserve(unsigned n) {
        size = 0;
        if (n > capacity) {
            if (data)
                GMemory::Free(data);
            capacity = n;
            data = n ? static_cast<T*>(GMemory::Alloc(n * sizeof(T))) : 0;
        }
    }

    __forceinline void PushBack(const T& value) {
        data[size++] = value;
    }
};

template<class Container> struct GFxCompactedFont {
    char pad0[0x30];
    int unk30;
    int unk34;
    float unk38, unk3C, unk40;
    unsigned FUN_009613D0(unsigned position);
};

class GFxFont {
public:
    virtual ~GFxFont();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual const char* GetName() const;

    char pad4[0xC];
    float unk10, unk14, unk18;
    int unk1C;
};

class GFxFontDataCompactedGfx : public GFxFont {
public:
    enum { BufferSize = 4096 };

    int unk20;
    GPodVector<unsigned char> bytes;
    GFxCompactedFont<GPodVector<unsigned char> > font;

    __forceinline void ReadBytes(GFxStream* stream, unsigned size, unsigned char* buffer) {
        bytes.ClearAndReserve(size);
        int total = 0;
        do {
            int count = (int)(size - total) > BufferSize ? BufferSize : size - total;
            int read = stream->FUN_00915D70(reinterpret_cast<char*>(buffer), count);
            total += read;
            if (read > 0) {
                // Indexing from the end preserves VC8's base and index register order.
                const unsigned char* end = buffer + BufferSize;
                for (int i = 0; i < read; ++i)
                    bytes.PushBack(end[i - BufferSize]);
            }
            if (read != count) {
                FUN_0090CDB0(stream, "Could not read tag DefineCompactedFont. Broken gfx file.\n");
                break;
            }
        } while (total < (int)size);
    }

    void FUN_00961A10(GFxLoadProcess* input, const Tag& tag);
};

// Reads the DefineCompactedFont payload and copies its metrics into the font.
// FUNCTION: 0x00961A10
void GFxFontDataCompactedGfx::FUN_00961A10(GFxLoadProcess* input, const Tag& tag) {
    GFxStream* stream = input->GetStream();
    FUN_00910540(stream, "reading DefineCompactedFont:\n");

    unsigned size = tag.size - 2;
    unsigned char* buffer = static_cast<unsigned char*>(GMemory::Alloc(BufferSize));
    ReadBytes(stream, size, buffer);

    font.FUN_009613D0(0);
    unk18 = font.unk40;
    unk10 = font.unk38;
    unk14 = font.unk3C;
    FUN_00910540(stream, "read font \"%s\"\n", GetName());
    unk1C = font.unk30;
    if (buffer)
        GMemory::Free(buffer);
}
