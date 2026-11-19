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
        void WriteWString(void* str);
        int unk0;
        unsigned char* cursor;
        int unk8;
        int consumed;
    };
    bool QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag);
    char pad0[0x168];
    std::deque<unsigned int> queue;
};

// stand-in body so the compiler knows WriteByte leaves ecx alone
__declspec(noinline) void DADM::PacketBuffer::WriteByte(unsigned char value)
{
    *cursor = value;
    cursor += 1;
    consumed += 1;
}

// FUNCTION: 0x004A6C70
bool DADM::QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag)
{
    PacketBuffer* a = new PacketBuffer();
    unsigned int total = *(unsigned int*)((char*)s1 + 0x14) + *(unsigned int*)((char*)s2 + 0x14)
        + *(unsigned int*)((char*)s3 + 0x14) + *(unsigned int*)((char*)s4 + 0x14);
    unsigned int size = total * 2 + 0x12;
    a->Allocate(size);
    a->WriteByte(1);
    a->WriteWString(s1);
    a->WriteWString(s2);
    a->WriteWString(s3);
    a->WriteWString(s4);
    a->WriteByte(flag);
    PacketBuffer* b = new PacketBuffer();
    s3 = b;
    b->Allocate(size + 4);
    b->WriteDword(a->unk8);
    b->WriteBytes((void*)a->unk0, a->unk8);
    queue.push_back((unsigned int*)&s3);
    return true;
}
