#include "DADM/PacketBuffer.h"

void operator_delete(void* p);

// FUNCTION: 0x004A8E60
void DADM::ProcessReceivedData()
{
    while (packet != 0) {
        if (unk14c == 0 && packet->Size() >= 4) {
            unk14c = packet->ReadDword();
            unk150 = true;
        } else if (!unk150) {
            return;
        }
        if (packet->Size() < unk14c) return;
        if (unk14c == packet->Size()) {
            ProcessPacket();
            packet->Free();
            PacketBuffer* q = packet;
            if (q != 0) {
                q->~PacketBuffer();
                operator_delete(q);
            }
            packet = 0;
        } else {
            if (unk14c >= packet->Size()) return;
            if (!ProcessPacket()) {
                unsigned int n = unk14c;
                PacketBuffer* b = packet;
                b->cursor += n;
                b->consumed += n;
            }
        }
        unk150 = false;
        unk14c = 0;
    }
}
