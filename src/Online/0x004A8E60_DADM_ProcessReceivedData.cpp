void operator_delete(void* p);

class DADM {
public:
    class PacketBuffer {
    public:
        int unk0;
        int cursor;
        int unk8;
        int consumed;
        unsigned int Size() const { return (unsigned int)(unk8 - cursor + unk0); }
        unsigned int ReadDword();
        void Free();
        ~PacketBuffer();
    };
    bool ProcessPacket();
    void ProcessReceivedData();
    char pad0[0x14c];
    unsigned int unk14C;
    bool unk150;
    PacketBuffer* unk154;
};

// FUNCTION: 0x004A8E60
void DADM::ProcessReceivedData()
{
    while (unk154 != 0) {
        if (unk14C == 0 && unk154->Size() >= 4) {
            unk14C = unk154->ReadDword();
            unk150 = true;
        } else if (!unk150) {
            return;
        }
        if (unk154->Size() < unk14C) return;
        if (unk14C == unk154->Size()) {
            ProcessPacket();
            unk154->Free();
            PacketBuffer* q = unk154;
            if (q != 0) {
                q->~PacketBuffer();
                operator_delete(q);
            }
            unk154 = 0;
        } else {
            if (unk14C >= unk154->Size()) return;
            if (!ProcessPacket()) {
                unsigned int n = unk14C;
                PacketBuffer* b = unk154;
                b->cursor += n;
                b->consumed += n;
            }
        }
        unk150 = false;
        unk14C = 0;
    }
}
