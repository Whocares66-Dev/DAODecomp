namespace std {
template<class T>
class deque {
public:
    void push_back(T* value);
    int unk[9];
};
}

class DADM {
public:
    class PacketBuffer {
    public:
        PacketBuffer() throw();
        bool Allocate(unsigned int size);
        void WriteByte(unsigned char value);
        void WriteDword(unsigned int value);
        void WriteBytes(void* src, unsigned int length);
        int unk0;
        unsigned char* cursor;   // +4
        int unk8;
        int consumed;            // +0xc
    };
    bool QueueCommand8(int value, void* unused, bool flag);
    int pad0[0x168 / 4];
    std::deque<unsigned int> queue;  // +0x168
};

__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

__declspec(noinline) void DADM::PacketBuffer::WriteDword(unsigned int value)
{
    *(unsigned int*)cursor = value;
    cursor += 4;
    consumed += 4;
}

// FUNCTION: 0x004A6E00
bool DADM::QueueCommand8(int value, void* unused, bool flag)
{
    PacketBuffer* a = new PacketBuffer();
    a->Allocate(6);
    a->WriteByte(0x08);
    a->WriteDword(value);
    a->WriteByte(flag);
    PacketBuffer* b = new PacketBuffer();
    value = (int)b;
    b->Allocate(10);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    queue.push_back((unsigned int*)&value);
    return true;
}
