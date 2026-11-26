#include <string.h>

// From src/ThirdParty_DirtySDK/0x0044A8C0_DirtySDK_ProtoUpnpParseDeviceDescription.cpp
namespace DirtySDK
{
unsigned char* XmlFind(unsigned char*, const char*);
unsigned char* XmlNext(unsigned char*);
unsigned char* XmlSkip(unsigned char*);
int XmlContentGetString(unsigned char*, char*, int, const char*);
unsigned char* ds_stristr(unsigned char*, unsigned char*);
int ds_strnicmp(const char*, const char*, unsigned int);
char* ds_strnzcpy(char*, const char*, size_t);
void ds_strnzcat(char*, const char*, int);
int ds_snzprintf(char*, int, const char*, ...);
extern char DAT_00ADFF52[];
extern char DAT_00AE6590[];
struct Buffer {
    int data[20];
};
// FUNCTION: 0x0044A8C0
int ProtoUpnpParseDeviceDescription(char* p)
{
    unsigned char* service;
    Buffer a, b, c;
    char* x = (char*)&a;
    char* y = (char*)&b;
    char* z = (char*)&c;
    unsigned char* xml = (unsigned char*)(p + 0xf49);
    unsigned char* node = XmlFind(xml, "root.URLBase");
    if (node)
        XmlContentGetString(node, p + 0xb0, 0x40, DAT_00ADFF52);
    node = XmlFind(xml, "root.device");
    while (node) {
        unsigned char* type = XmlFind(node, ".deviceType");
        XmlContentGetString(type, x, 0x50, DAT_00ADFF52);
        if (ds_stristr((unsigned char*)x, (unsigned char*)"WANConnectionDevice")) {
            memset(p + 0xf0, 0, 0x40);
            unsigned char* v = XmlFind(type, DAT_00AE6590);
            if (v)
                XmlContentGetString(v, p + 0xf0, 0x40, DAT_00ADFF52);
            memset(x, 0, 0x50);
            v = XmlFind(type, "manufacturer");
            if (v)
                XmlContentGetString(v, x, 0x50, DAT_00ADFF52);
            memset(y, 0, 0x50);
            v = XmlFind(type, "modelName");
            if (v)
                XmlContentGetString(v, y, 0x50, DAT_00ADFF52);
            memset(z, 0, 0x50);
            v = XmlFind(type, "modelNumber");
            if (v)
                XmlContentGetString(v, z, 0x50, DAT_00ADFF52);
            ds_snzprintf(p + 0x130, 0x7f, "%s %s %s", x, y, z);
            break;
        }
        unsigned char* next = XmlFind(node, ".deviceList.device");
        if (!next)
            next = XmlSkip(node);
        node = next;
    }
    for (service = XmlFind(node, ".serviceList.service"); service; service = XmlNext(service)) {
        memset(y, 0, 0x50);
        unsigned char* v = XmlFind(service, ".serviceType");
        if (v && XmlContentGetString(v, y, 0x50, DAT_00ADFF52) >= 0
            && ds_stristr((unsigned char*)y, (unsigned char*)"connection")) {
            memset(x, 0, 0x50);
            v = XmlFind(service, ".controlURL");
            if (v && XmlContentGetString(v, x, 0x50, DAT_00ADFF52) >= 0) {
                char* entry = p + 0x1e4 + *(int*)(p + 0x1e0) * 0x140;
                char* dst = entry + 0xc0;
                memset(dst, 0, 0x80);
                if (ds_strnicmp(x, "http", 4))
                    ds_strnzcpy(dst, p + 0xb0, 0x80);
                ds_strnzcat(dst, x, 0x80);
                memset(x, 0, 0x50);
                v = XmlFind(service, ".SCPDURL");
                if (v)
                    XmlContentGetString(v, x, 0x50, DAT_00ADFF52);
                dst = entry + 0x40;
                memset(dst, 0, 0x80);
                if (ds_strnicmp(x, "http", 4))
                    ds_strnzcpy(dst, p + 0xb0, 0x80);
                ds_strnzcat(dst, x, 0x80);
                ds_strnzcpy(entry, y, 0x40);
                ++*(int*)(p + 0x1e0);
            }
        }
    }
    int count = *(int*)(p + 0x1e0);
    return count > 0 ? 0 : -1;
}
}

// From src/ThirdParty_DirtySDK/0x0044B680_DirtySDK_ProtoUpnpIdle.cpp
namespace DirtySDK
{
struct ProtoUpnp;
extern ProtoUpnp* g_protoUpnp;
void ProtoUpnpUpdate(ProtoUpnp*);

// FUNCTION: 0x0044B680
void ProtoUpnpIdle()
{
    ProtoUpnpUpdate(g_protoUpnp);
}
}

// From src/ThirdParty_DirtySDK/0x0044B690_DirtySDK_ProtoUpnpCreate.cpp
namespace FESL
{
void* Alloc(unsigned, unsigned, int);
void Free(void*, unsigned, unsigned);
}
struct ProtoUdp;
struct ProtoHttpRef;
namespace DirtySDK
{
struct ProtoUpnp {
    int refs;
    int group;
    ProtoUdp* udp;
    ProtoHttpRef* http;
    char pad10[8];
    unsigned short family, port;
    unsigned char addr[4];
    int unk20, unk24;
    char pad28[0x6e4 - 0x28];
    int unk6e4;
    char pad6e8[8];
    int unk6f0, unk6f4, unk6f8, unk6fc;
    char pad700[5];
    char unk705;
    char rest[0x4f4c - 0x706];
};
extern ProtoUpnp* g_protoUpnp;
int DirtyMemGroupQuery();
ProtoUdp* ProtoUdpCreate(unsigned, int);
void ProtoUdpDestroy(ProtoUdp*);
ProtoHttpRef* ProtoHttpCreate(int);
int ProtoHttpControl(ProtoHttpRef*, int, int, int, void*);
void ProtoUpnpIdle(void*);
void NetConnIdleAdd(void (*)(void*), void*);
// FUNCTION: 0x0044B690
ProtoUpnp* ProtoUpnpCreate()
{
    int group = DirtyMemGroupQuery();
    ProtoUpnp* existing = g_protoUpnp;
    if (existing) {
        ++existing->refs;
        return existing;
    }
    ProtoUpnp* p = (ProtoUpnp*)FESL::Alloc(0x4f4c, 0x70757070, group);
    if (!p)
        return 0;
    memset(p, 0, 0x4f4c);
    p->group = group;
    p->udp = ProtoUdpCreate(0x400, 4);
    if (!p->udp) {
        FESL::Free(p, 0x70757070, p->group);
        return 0;
    }
    p->http = ProtoHttpCreate(0x400);
    if (!p->http) {
        ProtoUdpDestroy(p->udp);
        FESL::Free(p, 0x70757070, p->group);
        return 0;
    }
    ProtoHttpControl(p->http, 0x7370616d, 0, 0, 0);
    *(int*)p->addr = 0;
    p->addr[2] = 0xff;
    p->addr[1] = 0xff;
    p->port = 0;
    p->family = 2;
    p->unk20 = 0;
    p->unk24 = 0;
    p->addr[3] = 0xfa;
    p->addr[0] = 0xef;
    ((unsigned char*)&p->port)[0] = 7;
    ((unsigned char*)&p->port)[1] = 0x6c;
    p->unk6e4 = 0;
    p->unk6fc = 0x3840;
    p->unk6f8 = 0xe4a;
    p->unk6f4 = 0xe4a;
    p->unk705 = 1;
    p->unk6f0 = -1;
    NetConnIdleAdd(ProtoUpnpIdle, p);
    p->refs = 1;
    g_protoUpnp = p;
    return p;
}
}
