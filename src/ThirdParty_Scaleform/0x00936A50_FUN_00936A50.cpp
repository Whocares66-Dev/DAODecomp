#include <string.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned);
    static void* __stdcall Realloc(void*, unsigned);
    static void __stdcall Free(void*);
};

struct RCPtr {
    void* p;
    void Assign(const RCPtr&);
};

struct Logger;
struct GFxStream {
    int pad0[5];
    unsigned char unk14, unk15;
    short unk16;
    RCPtr unk18;
    int pad1C[3];
    int unk28, unk2C, unk30;
    unsigned char* unk34;

    void FUN_00915D20();
    bool FUN_00915C40(int);
    unsigned char FUN_00915B10();
    Logger* GetDword_0x4();
};

extern const char DAT_00B4AC10[];
void __cdecl FUN_00933CB0(GFxStream*, const char*, ...);

// The disassembler receives a two-word log context in ecx.
void FUN_009310B0();
typedef void (__thiscall *DisasmCall)(void*, const unsigned char*);

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size, packed;

    void FUN_009104C0(unsigned capacity);
    void FUN_00911590(unsigned count);

    __forceinline void Reserve(unsigned capacity, unsigned oldPacked) {
        unsigned flags = oldPacked >> 30;
        if (!flags || ((!((unsigned char)(flags >> 1) & 1) || capacity >= (oldPacked & 0x3fffffff)) &&
                       (!(flags & 1) || capacity))) {
            packed = (oldPacked & 0xc0000000) | capacity;
            T* p = data;
            if (!capacity) {
                if (p) GMemory::Free(p);
                data = 0;
            } else if (p) {
                data = (T*)GMemory::Realloc(p, capacity * sizeof(T));
            } else {
                data = (T*)GMemory::Alloc(capacity * sizeof(T));
                memset(data, 0, capacity * sizeof(T));
            }
        }
    }

    __forceinline void Resize(unsigned count) {
        unsigned oldPacked = packed;
        size = count;
        unsigned capacity = oldPacked & 0x3fffffff;
        if (!count) {
            Reserve(0, oldPacked);
        } else if (count > capacity || count <= (capacity >> 1)) {
            FUN_009104C0(count + (count >> 2));
        }
    }

    __forceinline void Append(const T& value) {
        unsigned count = size + 1;
        Resize(count);
        data[count - 1] = value;
    }
};

__forceinline unsigned char ReadByte(GFxStream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 1) s->FUN_00915D20();
    unsigned char value = s->unk34[s->unk28];
    s->unk28++;
    return value;
}

__forceinline unsigned short ReadWord(GFxStream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
    unsigned short value = (unsigned short)(s->unk34[s->unk28] | (s->unk34[s->unk28 + 1] << 8));
    s->unk28 += 2;
    return value;
}

// Caller 0x00937ED0 installs the GASActionBufferData vftable.
struct GASActionBufferData {
    int pad0[4];
    GArrayDataBase<unsigned char> actions;
    RCPtr unk1C;

    void FUN_00936A50(GFxStream*);
};

// Reads terminated ActionScript bytecode records and optionally disassembles them.
// FUNCTION: 0x00936A50
void GASActionBufferData::FUN_00936A50(GFxStream* stream) {
    unk1C.Assign(stream->unk18);
    GArrayDataBase<unsigned char>& buffer = actions;
    unsigned char opcode;
    do {
        int offset = actions.size;
        opcode = ReadByte(stream);
        buffer.Append(opcode);
        if (opcode & 0x80) {
            int length = ReadWord(stream);
            unsigned count = buffer.size + 1;
            buffer.FUN_00911590(count);
            buffer.data[count - 1] = (unsigned char)length;
            count = buffer.size + 1;
            buffer.FUN_00911590(count);
            buffer.data[count - 1] = (unsigned char)(length >> 8);
            if (length > 0) {
                int remaining = length;
                do {
                    buffer.Append(ReadByte(stream));
                } while (--remaining);
            }
        }
        if (stream->FUN_00915B10()) {
            FUN_00933CB0(stream, DAT_00B4AC10, offset);
            struct { Logger* logger; int level; } context;
            context.logger = stream->GetDword_0x4();
            context.level = 0x33;
            ((DisasmCall)FUN_009310B0)(&context, buffer.data + offset);
        }
    } while (opcode);
}
