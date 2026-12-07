// TOOLCHAIN: rtm
#include <winsock2.h>
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoUdp.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK
{
struct ProtoUpnpService
{
    char serviceType[0x40];
    char scpdUrl[0x80];
    char controlUrl[0x80];
};

struct ProtoUpnpCmd
{
    int cmd;
    int val1;
    int val2;
    void *ptr;
};

struct ProtoUpnpRef
{
    int refs;                     // +0x000
    int memGroup;                 // +0x004
    ProtoUdpRef *udp;             // +0x008
    ProtoHttpRef *http;           // +0x00C
    unsigned int localAddr;       // +0x010
    unsigned int lastTick;        // +0x014
    sockaddr_in multicastAddr;    // +0x018
    unsigned int status;          // +0x028
    int serviceIdx;               // +0x02C
    char statusText[0x80];        // +0x030
    char urlBase[0x40];           // +0x0B0
    char udn[0x40];               // +0x0F0
    char deviceDesc[0x7F];        // +0x130
    unsigned char found;          // +0x1AF
    unsigned int extAddr;         // +0x1B0
    unsigned int mapClient;       // +0x1B4
    int mapPort;                  // +0x1B8
    int pad1BC;                   // +0x1BC
    char mapDesc[0x1F];           // +0x1C0
    unsigned char mapEnabled;     // +0x1DF
    int serviceCount;             // +0x1E0
    ProtoUpnpService services[4]; // +0x1E4
    int reqState;                 // +0x6E4
    int bodyLen;                  // +0x6E8
    int errorCode;                // +0x6EC
    unsigned int hostAddr;        // +0x6F0
    int extPort;                  // +0x6F4
    int intPort;                  // +0x6F8
    int leaseDuration;            // +0x6FC
    const ProtoUpnpCmd *cmdPtr;   // +0x700
    unsigned char idle;           // +0x704
    unsigned char enabled;        // +0x705
    unsigned char hasMapping;     // +0x706
    unsigned char spam;           // +0x707
    unsigned char udpOpen;        // +0x708
    char actionName[0x40];        // +0x709
    char bodyBuf[0x800];          // +0x749
    char recvBuf[0x4000];         // +0xF49
};

struct HeaderBuf
{
    int data[64];
};

struct Buffer
{
    int data[20];
};

ProtoUpnpRef *g_protoUpnp;

char g_protoUpnpScratchBuf[16];

unsigned char *ds_stristr(unsigned char *, unsigned char *);

int ds_strnicmp(const char *, const char *, unsigned int);

char *ds_strnzcpy(char *, const char *, size_t);

int ds_snzprintf(char *, int, const char *, ...);

} // namespace DirtySDK

namespace DirtySDK
{
// The command scripts ProtoUpnpControl's 'macr' selects: 'dscg' (discover), 'addp' (add the port mapping) and 'test'
// (everything, with the host and external-port checks).
extern const ProtoUpnpCmd g_protoUpnpDescCmds[] = {
    {'disc', 0, 0, 0}, {'desc', 0, 0, 0}, {'gadr', 0, 0, 0}, {0, 0, 0, 0}};

extern const ProtoUpnpCmd g_protoUpnpCtrlCmds[] = {{'gprt', 0, 0, 0}, {'aprt', 0, 0, 0}, {0, 0, 0, 0}};

extern const ProtoUpnpCmd g_protoUpnpRootCmds[] = {
    {'disc', 0, 0, 0}, {'desc', 0, 0, 0},    {'sdsc', 0, 0, 0}, {'gadr', 0, 0, 0}, {'gprt', 0, 0, 0},
    {'aprt', 0, 0, 0}, {'dprt', 0, 0, 0},    {'host', 0, 0, 0}, {'aprt', 0, 0, 0}, {'gprt', 0, 0, 0},
    {'dprt', 0, 0, 0}, {'host', -1, 0, 0},   {'extp', 0, 0, 0}, {'aprt', 0, 0, 0}, {'gprt', 0, 0, 0},
    {'dprt', 0, 0, 0}, {'extp', 3000, 0, 0}, {'aprt', 0, 0, 0}, {'gprt', 0, 0, 0}, {'dprt', 0, 0, 0},
    {0, 0, 0, 0}};

// Real DirtySDK protoupnp.c state-to-command FourCC table (0x00BF1FBC..0x00BF1FE4, reqState 0..8 + sentinel)
int g_protoUpnpStateCmds[10] = {'idle', 'disc', 'desc', 'sdsc', 'gvar', 'gadr', 'gprt', 'dprt', 'aprt', -1};
} // namespace DirtySDK

namespace DirtySDK
{
// FUNCTION: 0x0044A4A0
static char *ProtoUpnpFormatInt(int value)
{
    ds_snzprintf(g_protoUpnpScratchBuf, sizeof(g_protoUpnpScratchBuf), "%d", value);
    return g_protoUpnpScratchBuf;
}

// FUNCTION: 0x0044A4C0
static void ProtoUpnpSendSsdpSearch(ProtoUpnpRef *ref)
{
    if (ref->udpOpen == 0)
    {
        if (ProtoUdpOpen(ref->udp, 0) == 0)
        {
            ref->udpOpen = 1;
        }
    }
    ProtoUdpSend(ref->udp,
                 "M-SEARCH * HTTP/1.1\r\n"
                 "Host:239.255.255.250:1900\r\n"
                 "ST:urn:schemas-upnp-org:device:WANConnectionDevice:1\r\n"
                 "Man:\"ssdp:discover\"\r\n"
                 "MX:3\r\n\r\n",
                 0x84, (const sockaddr *)&ref->multicastAddr);
}

// FUNCTION: 0x0044A500
static int ProtoUpnpParseSsdpResponse(ProtoUpnpRef *ref, char *buf)
{
    unsigned int locTag[3];
    strcpy((char *)locTag, "Location:");
    if (strncmp(buf, "HTTP", 4) != 0)
    {
        return 0;
    }
    if (ds_stristr((unsigned char *)buf, (unsigned char *)"urn:schemas-upnp-org:device:wanconnectiondevice") == 0)
    {
        return 0;
    }
    char *loc = (char *)ds_stristr((unsigned char *)buf, (unsigned char *)locTag);
    if (loc == 0)
    {
        return 0;
    }
    char *p = loc + 9;
    while (*p != 0 && *p <= ' ')
    {
        p++;
    }
    int i = 0;
    while (i < 0x7f && *p != 0 && *p != '\r' && *p != '\n')
    {
        ref->statusText[i++] = *p++;
    }
    ref->statusText[i] = 0;
    char *http = (char *)ds_stristr((unsigned char *)ref->statusText, (unsigned char *)"http");
    if (http != 0)
    {
        char *slash = (char *)ds_stristr((unsigned char *)http, (unsigned char *)"//");
        if (slash != 0)
        {
            char *end = (char *)strchr((const char *)(slash + 2), '/');
            if (end != 0)
            {
                ds_strsubzcpy(ref->urlBase, 0x40, ref->statusText, (int)(end - ref->statusText));
            }
        }
    }
    ref->found = 1;
    ref->reqState = 0;
    return 1;
}

// FUNCTION: 0x0044A620
static const char *ProtoUpnpGetHostText(ProtoUpnpRef *ref)
{
    unsigned int addr = ref->hostAddr;
    if (addr != (unsigned int)-1 && addr != 0)
    {
        return SocketInAddrGetText(addr);
    }
    return "";
}

// FUNCTION: 0x0044A640
static void ProtoUpnpResetRequest(ProtoUpnpRef *ref)
{
    ref->errorCode = 0;
    ref->idle = 1;
    memset(ref->recvBuf, 0, sizeof(ref->recvBuf));
    if (ref->http != 0)
    {
        ProtoHttpControl(ref->http, 'keep', 0, 0, 0);
    }
}

// FUNCTION: 0x0044A690
static int ProtoUpnpPollResponse(ProtoUpnpRef *ref)
{
    ProtoHttpUpdate(ref->http);
    int res = ProtoHttpRecvAll(ref->http, ref->recvBuf, sizeof(ref->recvBuf));
    if (res > 0)
    {
        ref->idle = 0;
        ref->reqState = 0;
        return 1;
    }
    if (res < 0)
    {
        ref->idle = 0;
        ref->reqState = 0;
        return -1;
    }
    return 0;
}

// FUNCTION: 0x0044A6E0
static void ProtoUpnpBeginSoapRequest(ProtoUpnpRef *ref, const char *action)
{
    HeaderBuf hdrBuf;
    char *hdr = (char *)&hdrBuf;
    ds_snzprintf(hdr, sizeof(hdrBuf),
                 "User-Agent: Custom/1.0\r\n"
                 "Content-Type: text/xml; charset=\"utf-8\"\r\n"
                 "SOAPAction: \"%s#%s\"\r\n"
                 "Cache-Control: no-cache\r\n",
                 ref->services[ref->serviceIdx].serviceType, action);
    ProtoHttpControl(ref->http, 'apnd', 0, 0, hdr);
    ref->bodyLen = ds_snzprintf(ref->bodyBuf, sizeof(ref->bodyBuf),
                                "<s:Envelope "
                                "s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" "
                                "xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\">\r\n"
                                " <s:Body>\r\n"
                                "  <u:%s xmlns:u=\"%s\">\r\n",
                                action, ref->services[ref->serviceIdx].serviceType);
    ds_strnzcpy(ref->actionName, action, sizeof(ref->actionName));
}

// FUNCTION: 0x0044A770
static void ProtoUpnpAddSoapArgument(ProtoUpnpRef *ref, const char *name, const char *value)
{
    char *buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(buf, len, "   <%s>%s</%s>\r\n", name, value, name);
}

// FUNCTION: 0x0044A7B0
static void ProtoUpnpEndSoapRequest(ProtoUpnpRef *ref)
{
    char *buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(buf, len, "  </u:%s>\r\n </s:Body>\r\n</s:Envelope>\r\n\r\n", ref->actionName);
}

// FUNCTION: 0x0044A7F0
static void ProtoUpnpSendSoapRequest(ProtoUpnpRef *ref)
{
    if (ref->idle == 1)
    {
        ref->reqState = 0;
        return;
    }
    ProtoUpnpResetRequest(ref);
    ProtoHttpPost(ref->http, ref->services[ref->serviceIdx].controlUrl, ref->bodyBuf, ref->bodyLen, 0);
}

// FUNCTION: 0x0044A840
static int ProtoUpnpCheckResponse(ProtoUpnpRef *ref)
{
    int res = ProtoUpnpPollResponse(ref);
    if (res == 0)
    {
        return 0;
    }
    int code = ProtoHttpStatus(ref->http, 'code', 0, 0);
    if (code != 200)
    {
        if (code == 500)
        {
            const char *xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:Fault.detail.UPnPError");
            if (xml != 0)
            {
                xml = XmlFind(xml, ".errorCode");
                if (xml != 0)
                {
                    ref->errorCode = XmlContentGetInteger((unsigned char *)xml, 0);
                }
            }
        }
        res = -1;
    }
    return res;
}

// FUNCTION: 0x0044A8C0
int ProtoUpnpParseDeviceDescription(ProtoUpnpRef *ref)
{
    const char *service;
    Buffer a, b, c;
    char *x = (char *)&a;
    char *y = (char *)&b;
    char *z = (char *)&c;
    const char *xml = ref->recvBuf;
    const char *node = XmlFind(xml, "root.URLBase");
    if (node)
        XmlContentGetString(node, (unsigned char *)ref->urlBase, 0x40, (const unsigned char *)"");
    node = XmlFind(xml, "root.device");
    while (node)
    {
        const char *type = XmlFind(node, ".deviceType");
        XmlContentGetString(type, (unsigned char *)x, 0x50, (const unsigned char *)"");
        if (ds_stristr((unsigned char *)x, (unsigned char *)"WANConnectionDevice"))
        {
            memset(ref->udn, 0, 0x40);
            const char *v = XmlFind(type, "UDN");
            if (v)
                XmlContentGetString(v, (unsigned char *)ref->udn, 0x40, (const unsigned char *)"");
            memset(x, 0, 0x50);
            v = XmlFind(type, "manufacturer");
            if (v)
                XmlContentGetString(v, (unsigned char *)x, 0x50, (const unsigned char *)"");
            memset(y, 0, 0x50);
            v = XmlFind(type, "modelName");
            if (v)
                XmlContentGetString(v, (unsigned char *)y, 0x50, (const unsigned char *)"");
            memset(z, 0, 0x50);
            v = XmlFind(type, "modelNumber");
            if (v)
                XmlContentGetString(v, (unsigned char *)z, 0x50, (const unsigned char *)"");
            ds_snzprintf(ref->deviceDesc, 0x7f, "%s %s %s", x, y, z);
            break;
        }
        const char *next = XmlFind(node, ".deviceList.device");
        if (!next)
            next = (const char *)XmlSkip((unsigned char *)node);
        node = next;
    }
    for (service = XmlFind(node, ".serviceList.service"); service;
         service = (const char *)XmlNext((unsigned char *)service))
    {
        memset(y, 0, 0x50);
        const char *v = XmlFind(service, ".serviceType");
        if (v && XmlContentGetString(v, (unsigned char *)y, 0x50, (const unsigned char *)"") >= 0 &&
            ds_stristr((unsigned char *)y, (unsigned char *)"connection"))
        {
            memset(x, 0, 0x50);
            v = XmlFind(service, ".controlURL");
            if (v && XmlContentGetString(v, (unsigned char *)x, 0x50, (const unsigned char *)"") >= 0)
            {
                ProtoUpnpService *entry = &ref->services[ref->serviceCount];
                char *dst = entry->controlUrl;
                memset(dst, 0, 0x80);
                if (ds_strnicmp(x, "http", 4))
                    ds_strnzcpy(dst, ref->urlBase, 0x80);
                ds_strnzcat(dst, x, 0x80);
                memset(x, 0, 0x50);
                v = XmlFind(service, ".SCPDURL");
                if (v)
                    XmlContentGetString(v, (unsigned char *)x, 0x50, (const unsigned char *)"");
                dst = entry->scpdUrl;
                memset(dst, 0, 0x80);
                if (ds_strnicmp(x, "http", 4))
                    ds_strnzcpy(dst, ref->urlBase, 0x80);
                ds_strnzcat(dst, x, 0x80);
                ds_strnzcpy(entry->serviceType, y, 0x40);
                ++ref->serviceCount;
            }
        }
    }
    int count = ref->serviceCount;
    return count > 0 ? 0 : -1;
}

// FUNCTION: 0x0044AC60
static int ProtoUpnpParseExternalAddress(ProtoUpnpRef *ref)
{
    const char *xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetExternalIPAddressResponse");
    if (xml != 0)
    {
        ref->extAddr = XmlContentGetAddress((unsigned char *)xml, 0);
        if (ref->extAddr == 0)
        {
            const char *sub = XmlFind(xml, ".NewExternalIPAddress");
            if (sub != 0)
            {
                ref->extAddr = XmlContentGetAddress((unsigned char *)sub, 0);
            }
        }
    }
    return (ref->extAddr != 0) ? 0 : -1;
}

// FUNCTION: 0x0044ACD0
static void ProtoUpnpParsePortMappingEntry(ProtoUpnpRef *ref)
{
    const char *xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetSpecificPortMappingEntryResponse");
    if (xml != 0)
    {
        const char *sub = XmlFind(xml, ".NewInternalClient");
        if (sub != 0)
        {
            ref->mapClient = XmlContentGetAddress((unsigned char *)sub, 0);
        }
        sub = XmlFind(xml, ".NewInternalPort");
        if (sub != 0)
        {
            ref->mapPort = XmlContentGetInteger((unsigned char *)sub, 0);
        }
        sub = XmlFind(xml, ".NewEnabled");
        if (sub != 0)
        {
            ref->mapEnabled = (unsigned char)XmlContentGetInteger((unsigned char *)sub, 0);
        }
        memset(ref->mapDesc, 0, sizeof(ref->mapDesc));
        sub = XmlFind(xml, ".NewPortMappingDescription");
        if (sub != 0)
        {
            XmlContentGetString(sub, (unsigned char *)ref->mapDesc, sizeof(ref->mapDesc), (const unsigned char *)"");
        }
    }
}

// FUNCTION: 0x0044ADB0
int __cdecl ProtoUpnpControl(ProtoUpnpRef *ref, int select, int value, int value2, void *ptr)
{
    if (select == 'abrt')
    {
        ref->reqState = 0;
        ref->idle = 0;
        return 0;
    }
    if (select == 'extp')
    {
        ref->extPort = value;
        return 0;
    }
    if (select == 'host')
    {
        ref->hostAddr = value;
        return 0;
    }
    if (select == 'intp')
    {
        ref->intPort = value;
        return 0;
    }
    if (select == 'ldur')
    {
        ref->leaseDuration = value;
        return 0;
    }
    if (select == 'port')
    {
        ref->extPort = value;
        ref->intPort = value;
        return 0;
    }
    if (select == 'spam')
    {
        ProtoHttpControl(ref->http, 'spam', value, 0, 0);
        ref->spam = (unsigned char)value;
        return 0;
    }
    if (ref->reqState != 0 || ref->idle != 0)
    {
        return -1;
    }
    if (select == 'macr')
    {
        if (value == 'dscg')
        {
            ref->cmdPtr = g_protoUpnpDescCmds;
        }
        else if (value == 'addp')
        {
            ref->cmdPtr = g_protoUpnpCtrlCmds;
        }
        else if (value == 'test')
        {
            ref->cmdPtr = g_protoUpnpRootCmds;
        }
        else
        {
            ref->cmdPtr = (ProtoUpnpCmd *)ptr;
        }
        ProtoUpnpControl(ref, ref->cmdPtr->cmd, ref->cmdPtr->val1, ref->cmdPtr->val2, ref->cmdPtr->ptr);
        return 0;
    }
    if (select == 'disc')
    {
        memset(ref->statusText, 0, 0x6b4);
        ref->lastTick = NetTick() - 15000;
        ref->status = 0;
        ref->reqState = 1;
        return 0;
    }
    if (ref->found != 1)
    {
        return -1;
    }
    if (select == 'desc')
    {
        ds_strnzcpy(ref->actionName, "Description", sizeof(ref->actionName));
        ProtoUpnpResetRequest(ref);
        ProtoHttpGet(ref->http, ref->statusText, 0);
        ref->reqState = 2;
        return 0;
    }
    if (ref->serviceCount == 0)
    {
        return -1;
    }
    if (select == 'aprt')
    {
        if (ref->localAddr == 0)
        {
            ref->localAddr = NetConnStatus('addr', 0, 0, 0);
        }
        if (ref->hasMapping == 0)
        {
            ProtoUpnpBeginSoapRequest(ref, "AddPortMapping");
            ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
            ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
            ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
            ProtoUpnpAddSoapArgument(ref, "NewInternalPort", ProtoUpnpFormatInt(ref->intPort));
            ProtoUpnpAddSoapArgument(ref, "NewInternalClient", SocketInAddrGetText(ref->localAddr));
            ProtoUpnpAddSoapArgument(ref, "NewPortMappingDescription", "EA Tunnel");
            ProtoUpnpAddSoapArgument(ref, "NewLeaseDuration", ProtoUpnpFormatInt(ref->leaseDuration));
            ProtoUpnpAddSoapArgument(ref, "NewEnabled", ProtoUpnpFormatInt(ref->enabled));
            ProtoUpnpEndSoapRequest(ref);
            ProtoUpnpSendSoapRequest(ref);
            ref->reqState = 8;
        }
        else
        {
            ProtoUpnpControl(ref, 'dprt', 0, 0, 0);
            if (ref->cmdPtr != 0)
            {
                ref->cmdPtr--;
            }
        }
        return 0;
    }
    if (select == 'dprt')
    {
        ProtoUpnpBeginSoapRequest(ref, "DeletePortMapping");
        ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
        ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
        ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 7;
        return 0;
    }
    if (select == 'gadr')
    {
        ProtoUpnpBeginSoapRequest(ref, "GetExternalIPAddress");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 5;
        return 0;
    }
    if (select == 'ggpt')
    {
        ProtoUpnpBeginSoapRequest(ref, "GetGenericPortMappingEntry");
        ProtoUpnpAddSoapArgument(ref, "NewPortMappingIndex", ProtoUpnpFormatInt(value));
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 6;
        return 0;
    }
    if (select == 'gprt')
    {
        ProtoUpnpBeginSoapRequest(ref, "GetSpecificPortMappingEntry");
        ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
        ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
        ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 6;
        return 0;
    }
    if (select == 'gvar')
    {
        ProtoUpnpBeginSoapRequest(ref, "QueryStateVariable");
        ProtoUpnpAddSoapArgument(ref, "varName", (const char *)ptr);
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 4;
        return 0;
    }
    if (select == 'sdsc')
    {
        ds_strnzcpy(ref->actionName, "ServiceDesc", sizeof(ref->actionName));
        ProtoUpnpResetRequest(ref);
        ProtoHttpGet(ref->http, ref->services[ref->serviceIdx].scpdUrl, 0);
        ref->reqState = 3;
        return 0;
    }
    return -1;
}

static __forceinline void ProtoUpnpRequestExternalAddress(ProtoUpnpRef *ref)
{
    if (ref->reqState == 0 && ref->idle == 0 && ref->found == 1 && ref->serviceCount != 0)
    {
        ProtoUpnpBeginSoapRequest(ref, "GetExternalIPAddress");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 5;
    }
}

static __forceinline void ProtoUpnpAddPortMapping(ProtoUpnpRef *ref)
{
    if (ref->reqState == 0 && ref->idle == 0 && ref->found == 1 && ref->serviceCount != 0)
    {
        if (ref->localAddr == 0)
        {
            ref->localAddr = NetConnStatus('addr', 0, 0, 0);
        }
        if (ref->hasMapping == 0)
        {
            ProtoUpnpBeginSoapRequest(ref, "AddPortMapping");
            ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
            ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
            ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
            ProtoUpnpAddSoapArgument(ref, "NewInternalPort", ProtoUpnpFormatInt(ref->intPort));
            ProtoUpnpAddSoapArgument(ref, "NewInternalClient", SocketInAddrGetText(ref->localAddr));
            ProtoUpnpAddSoapArgument(ref, "NewPortMappingDescription", "EA Tunnel");
            ProtoUpnpAddSoapArgument(ref, "NewLeaseDuration", ProtoUpnpFormatInt(ref->leaseDuration));
            ProtoUpnpAddSoapArgument(ref, "NewEnabled", ProtoUpnpFormatInt(ref->enabled));
            ProtoUpnpEndSoapRequest(ref);
            ProtoUpnpSendSoapRequest(ref);
            ref->reqState = 8;
        }
        else
        {
            ProtoUpnpControl(ref, 'dprt', 0, 0, 0);
            if (ref->cmdPtr != 0)
            {
                ref->cmdPtr--;
            }
        }
    }
}

// FUNCTION: 0x0044B290
void __cdecl ProtoUpnpUpdate(ProtoUpnpRef *ref)
{
    int senderStorage[4];
    ProtoUdpSender &sender = *(ProtoUdpSender *)senderStorage;
    unsigned int tick = NetTick();
    int res;

    if (ref->reqState == 0 && ref->cmdPtr != 0)
    {
        const ProtoUpnpCmd *cmd = ++ref->cmdPtr;
        int sel = cmd->cmd;
        if (sel != 0)
        {
            ProtoUpnpControl(ref, sel, cmd->val1, cmd->val2, cmd->ptr);
        }
        else
        {
            ref->cmdPtr = 0;
        }
    }

    if (ref->reqState == 1)
    {
        if ((int)(tick - ref->lastTick) >= 15000)
        {
            ProtoUpnpSendSsdpSearch(ref);
            ref->lastTick += 15000;
        }
        ProtoUdpUpdate(ref->udp);
        res = ProtoUdpRecv(ref->udp, ref->recvBuf, 0x400, &sender);
        if (res > 0)
        {
            ref->recvBuf[res] = 0;
            ProtoUpnpParseSsdpResponse(ref, ref->recvBuf);
            ref->status |= 1;
        }
    }

    if (ref->reqState == 2)
    {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0)
        {
            if (ProtoUpnpParseDeviceDescription(ref) >= 0)
            {
                ref->status |= 2;
            }
            else
            {
                ref->reqState = 0;
            }
        }
        else if (res < 0)
        {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 3)
    {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0)
        {
        }
        else if (res < 0)
        {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 4)
    {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0)
        {
        }
        else if (res < 0)
        {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 5)
    {
        res = ProtoUpnpCheckResponse(ref);
        if (res > 0)
        {
            if (ProtoUpnpParseExternalAddress(ref) >= 0)
            {
                ref->status |= 4;
            }
            else if (ref->serviceIdx < ref->serviceCount - 1)
            {
                ref->serviceIdx++;
                ProtoUpnpRequestExternalAddress(ref);
            }
        }
        else if (res < 0)
        {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 6)
    {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0)
        {
            if (res > 0)
            {
                ProtoUpnpParsePortMappingEntry(ref);
                ref->hasMapping = 1;
            }
            else
            {
                if (ref->errorCode == 0x2ca)
                {
                    ref->hasMapping = 0;
                }
                else if (ref->errorCode == 0x1f5)
                {
                    ref->hasMapping = 0;
                }
                else
                {
                    ref->reqState = 0;
                }
            }
        }
    }

    if (ref->reqState == 7)
    {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0)
        {
            if (res > 0)
            {
                ref->status |= 0x10;
                ref->hasMapping = 0;
            }
            else
            {
                if (ref->errorCode == 0x2ca)
                {
                    ref->hasMapping = 0;
                }
                else
                {
                    ref->reqState = 0;
                }
            }
        }
    }

    if (ref->reqState == 8)
    {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0)
        {
            if (res > 0)
            {
                ref->status |= 8;
            }
            else
            {
                if (ref->errorCode == 0x2cc)
                {
                    ref->reqState = 0;
                    return;
                }
                if (ref->errorCode == 0x2d5)
                {
                    ref->leaseDuration = 0;
                }
                else if (ref->errorCode == 0x2d6)
                {
                    ref->hostAddr = 0;
                }
                else if (ref->leaseDuration != 0)
                {
                    ref->leaseDuration = 0;
                }
                else if (ref->hostAddr != 0)
                {
                    ref->hostAddr = 0;
                }
                else
                {
                    ref->reqState = 0;
                    return;
                }
                ProtoUpnpAddPortMapping(ref);
            }
        }
    }
}

// FUNCTION: 0x0044B680
void ProtoUpnpIdle()
{
    ProtoUpnpUpdate(g_protoUpnp);
}

// FUNCTION: 0x0044B690
ProtoUpnpRef *ProtoUpnpCreate()
{
    int group = DirtyMemGroupQuery();
    ProtoUpnpRef *existing = g_protoUpnp;
    if (existing)
    {
        ++existing->refs;
        return existing;
    }
    ProtoUpnpRef *p = (ProtoUpnpRef *)FESL::Alloc(0x4f4c, 0x70757070, group);
    if (!p)
        return 0;
    memset(p, 0, 0x4f4c);
    p->memGroup = group;
    p->udp = ProtoUdpCreate(0x400, 4);
    if (!p->udp)
    {
        FESL::Free(p, 0x70757070, p->memGroup);
        return 0;
    }
    p->http = ProtoHttpCreate(0x400);
    if (!p->http)
    {
        ProtoUdpDestroy(p->udp);
        FESL::Free(p, 0x70757070, p->memGroup);
        return 0;
    }
    ProtoHttpControl(p->http, 0x7370616d, 0, 0, 0);
    *(int *)&p->multicastAddr.sin_addr = 0;
    ((unsigned char *)&p->multicastAddr.sin_addr)[2] = 0xff;
    ((unsigned char *)&p->multicastAddr.sin_addr)[1] = 0xff;
    p->multicastAddr.sin_port = 0;
    p->multicastAddr.sin_family = 2;
    ((int *)p->multicastAddr.sin_zero)[0] = 0;
    ((int *)p->multicastAddr.sin_zero)[1] = 0;
    ((unsigned char *)&p->multicastAddr.sin_addr)[3] = 0xfa;
    ((unsigned char *)&p->multicastAddr.sin_addr)[0] = 0xef;
    ((unsigned char *)&p->multicastAddr.sin_port)[0] = 7;
    ((unsigned char *)&p->multicastAddr.sin_port)[1] = 0x6c;
    p->reqState = 0;
    p->leaseDuration = 0x3840;
    p->intPort = 0xe4a;
    p->extPort = 0xe4a;
    p->enabled = 1;
    p->hostAddr = -1;
    NetConnIdleAdd((NetConnIdleCallback)ProtoUpnpIdle, p);
    p->refs = 1;
    g_protoUpnp = p;
    return p;
}

// FUNCTION: 0x0044B7D0
void ProtoUpnpDestroy(ProtoUpnpRef *state)
{
    --state->refs;
    if (state->refs <= 0)
    {
        ProtoHttpDestroy(state->http);
        ProtoUdpDestroy(state->udp);
        NetConnIdleDel((NetConnIdleCallback)ProtoUpnpIdle, state);
        FESL::Free(state, 0x70757070, state->memGroup);
        g_protoUpnp = 0;
    }
}
} // namespace DirtySDK
