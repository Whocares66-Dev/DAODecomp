#include <string.h>
namespace FESL { void* Alloc(unsigned, unsigned, int); }
namespace DirtySDK {
struct NetCrit { int pad[9]; };
struct ProtoUdp { int unk0; NetCrit crit; int group; char* buffer; unsigned size; unsigned capacity; int unk38; unsigned unk3C; int unk40, unk44, unk48, unk4C; };
int DirtyMemGroupQuery();
void NetCritInit(NetCrit*, char*);
// FUNCTION: 0x0044F530
ProtoUdp* ProtoUdpCreate(unsigned size, int count) {
    unsigned capacity = ((size + 3) & ~3) + 0x14;
    capacity *= count;
    int group = DirtyMemGroupQuery();
    ProtoUdp* p = (ProtoUdp*)FESL::Alloc(capacity + 0x50, 'pudp', group);
    if (!p) return 0;
    memset(p, 0, 0x50);

    p->group = group;
    p->unk0 = 0;
    NetCritInit(&p->crit, "protoudp");
    p->buffer = (char*)p + 0x50;
    p->size = size;
    p->capacity = capacity;
    p->unk38 = 0;
    p->unk3C = (size + 0x14) % capacity;
    memset((void*)&p->unk40, 0, 16);
    return p;
}
}



