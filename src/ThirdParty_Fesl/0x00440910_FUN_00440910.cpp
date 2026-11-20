class PhysicsMemoryReadStream { public: int unk0; void vfunction8(const char* data); };
class BufferTail { public: void FUN_00440760(const char* data); };
class FeslBuffer {
public:
    int unk0, unk4, unk8;
    PhysicsMemoryReadStream stream;
    BufferTail tail;
    FeslBuffer* FUN_00433270(const char* first, const char* last);
    FeslBuffer* FUN_00440910(const char** data);
};
// FUNCTION: 0x00440910
FeslBuffer* FeslBuffer::FUN_00440910(const char** data) {
    unk0 = 0; unk4 = 0; unk8 = 0;
    stream.vfunction8((const char*)(data + 3));
    FUN_00433270(data[0], data[1]);
    tail.FUN_00440760((const char*)(data + 4));
    return this;
}

