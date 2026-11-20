#include <string.h>
namespace FESL { void* Alloc(unsigned, int, int); }
namespace DirtySDK {
struct ProtoHttpRef { void* ssl; int unk04[2]; int group; int unk10[2]; int unk18; int unk1c[6]; void* buffer; int size; int unk3c[5]; int redirects; int unk54; int timeout; int pad5c[(0xd6c-0x5c)/4]; unsigned char flag6c, flag6d; };
int DirtyMemGroupQuery();
void* ProtoSSLCreate();
void ProtoHttpDestroy(int);
// FUNCTION: 0x00447960
ProtoHttpRef* ProtoHttpCreate(int size) {
 int group = DirtyMemGroupQuery();
 if (size < 0x1000) size = 0x1000;
 ProtoHttpRef* p = (ProtoHttpRef*)FESL::Alloc(0xd74, 0x70687470, group);
 if (!p) goto fail;
 memset(p, 0, 0xd74);
 p->ssl = ProtoSSLCreate();
 if (!p->ssl) { ProtoHttpDestroy((int)p); p = 0; return p; }
 p->buffer = FESL::Alloc(size, 0x70687470, group);
 if (!p->buffer) { ProtoHttpDestroy((int)p); p = 0; return p; }
 p->group = group; p->flag6d = 1; p->flag6c = 1; p->size = size; p->unk18 = 0; p->timeout = 30000; p->redirects = 3;
 return p;
 destroy: ProtoHttpDestroy((int)p);
 fail: return 0;
}
}
