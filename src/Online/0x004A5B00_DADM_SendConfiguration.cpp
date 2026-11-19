class DADM {
public:
    class PacketBuffer {
    public:
        PacketBuffer() throw();
        bool Allocate(unsigned int size);
        void WriteByte(unsigned char value);
        void WriteDword(unsigned int value);
        void WriteBytes(void* src, unsigned int length);
        void WriteWString(void* str);
        int unk0;
        unsigned char* cursor;
        int unk8;
        int consumed;
    };
    bool SendToControlSocket(void* data, unsigned int length);
    bool SendConfiguration(void* idString);
};

// stand-in body of WriteByte (0x004A4A50), defined earlier so the callee-clobber tracking matches
__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

// FUNCTION: 0x004A5B00
bool DADM::SendConfiguration(void* idString)
{
    PacketBuffer* a = new PacketBuffer();
    unsigned int len = *(unsigned int*)((char*)idString + 0x14) * 2 + 5;
    a->Allocate(len);
    a->WriteByte(0x0c);
    a->WriteWString(idString);
    PacketBuffer* b = new PacketBuffer();
    b->Allocate(len + 4);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    unsigned int n = b->unk8;
    void* data = (void*)b->unk0;
    return SendToControlSocket(data, n);
}
