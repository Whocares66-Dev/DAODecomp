namespace std {
template<class T>
class deque {
public:
    void push_back(unsigned int* value);
    int unk[9];
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

class DADM {
public:
    class PacketBuffer {
    public:
        PacketBuffer();
        bool Allocate(unsigned int size);
        void WriteByte(unsigned char value);
        void WriteDword(unsigned int value);
        void WriteBytes(void* src, unsigned int length);
        int unk0;
        int unk4;
        int unk8;
        int unkC;
    };
    bool RequestFullStatus();
    void ClearMessageEntries();
    int pad0[0x168 / 4];
    std::deque<unsigned int> queue;  // +0x168
};

// FUNCTION: 0x004A8360
bool DADM::RequestFullStatus()
{
    ClearMessageEntries();
    PacketBuffer* first;
    void* p = operator_new(0x10);
    if (p != 0) {
        first = new (p) PacketBuffer();
    } else {
        first = 0;
    }
    first->Allocate(5);
    first->WriteByte(9);
    PacketBuffer* second;
    void* q = operator_new(0x10);
    if (q != 0) {
        second = new (q) PacketBuffer();
    } else {
        second = 0;
    }
    unsigned int local = (unsigned int)second;
    second->Allocate(9);
    second->WriteDword(first->unk8);
    second->WriteBytes((void*)first->unk0, first->unk8);
    queue.push_back(&local);
    return true;
}
