#include <string.h>
namespace FESL { void* Alloc(unsigned, unsigned, int); void Free(void*, unsigned, unsigned); }
struct ProtoUdp; struct ProtoHttpRef;
namespace DirtySDK {
struct ProtoUpnp { int refs; int group; ProtoUdp* udp; ProtoHttpRef* http; char pad10[8]; unsigned short family, port; unsigned char addr[4]; int unk20, unk24; char pad28[0x6e4-0x28]; int unk6e4; char pad6e8[8]; int unk6f0, unk6f4, unk6f8, unk6fc; char pad700[5]; char unk705; char rest[0x4f4c-0x706]; };
extern ProtoUpnp* g_protoUpnp;
int DirtyMemGroupQuery(); ProtoUdp* ProtoUdpCreate(unsigned,int); void ProtoUdpDestroy(ProtoUdp*); ProtoHttpRef* ProtoHttpCreate(int); int ProtoHttpControl(ProtoHttpRef*,int,int,int,void*); void ProtoUpnpIdle(void*); void NetConnIdleAdd(void (*)(void*),void*);
// FUNCTION: 0x0044B690
ProtoUpnp* ProtoUpnpCreate() {
 int group = DirtyMemGroupQuery();
 ProtoUpnp* existing = g_protoUpnp;
 if (existing) { ++existing->refs; return existing; }
 ProtoUpnp* p = (ProtoUpnp*)FESL::Alloc(0x4f4c,0x70757070,group);
 if (!p) return 0;
 memset(p,0,0x4f4c); p->group=group;
 p->udp=ProtoUdpCreate(0x400,4);
 if (!p->udp) { FESL::Free(p,0x70757070,p->group); return 0; }
 p->http=ProtoHttpCreate(0x400);
 if (!p->http) { ProtoUdpDestroy(p->udp); FESL::Free(p,0x70757070,p->group); return 0; }
 ProtoHttpControl(p->http,0x7370616d,0,0,0);
 *(int*)p->addr=0; p->addr[2]=0xff; p->addr[1]=0xff; p->port=0; p->family=2; p->unk20=0; p->unk24=0; p->addr[3]=0xfa; p->addr[0]=0xef; ((unsigned char*)&p->port)[0]=7; ((unsigned char*)&p->port)[1]=0x6c;
 p->unk6e4=0; p->unk6fc=0x3840; p->unk6f8=0xe4a; p->unk6f4=0xe4a; p->unk705=1; p->unk6f0=-1;
 NetConnIdleAdd(ProtoUpnpIdle,p); p->refs=1; g_protoUpnp=p; return p;
}
}

