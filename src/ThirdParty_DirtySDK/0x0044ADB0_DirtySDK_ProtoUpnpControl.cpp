#include <string.h>
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoUdp.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Util.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

extern char DAT_00c1e61c[16];

struct ProtoUpnpCmd {
    int cmd;
    int val1;
    int val2;
    void* ptr;
};

extern ProtoUpnpCmd DAT_00ae60f8[];
extern ProtoUpnpCmd DAT_00ae6138[];
extern ProtoUpnpCmd DAT_00ae6168[];

struct ProtoUpnpService {
    char serviceType[0x40];
    char scpdUrl[0x80];
    char controlUrl[0x80];
};

struct ProtoUpnpRef {
    int refs;                       // +0x000
    int memGroup;                   // +0x004
    ProtoUdpRef* udp;               // +0x008
    ProtoHttpRef* http;             // +0x00C
    unsigned int localAddr;         // +0x010
    unsigned int lastTick;          // +0x014
    char multicastAddr[16];         // +0x018
    unsigned int status;            // +0x028
    int serviceIdx;                 // +0x02C
    char statusText[0x80];          // +0x030
    char urlBase[0x40];             // +0x0B0
    char padF0[0xBF];               // +0x0F0
    unsigned char found;            // +0x1AF
    unsigned int extAddr;           // +0x1B0
    unsigned int mapClient;         // +0x1B4
    int mapPort;                    // +0x1B8
    int pad1BC;                     // +0x1BC
    char mapDesc[0x1F];             // +0x1C0
    unsigned char mapEnabled;       // +0x1DF
    int serviceCount;               // +0x1E0
    ProtoUpnpService services[4];   // +0x1E4
    int reqState;                   // +0x6E4
    int bodyLen;                    // +0x6E8
    int errorCode;                  // +0x6EC
    unsigned int hostAddr;          // +0x6F0
    int extPort;                    // +0x6F4
    int intPort;                    // +0x6F8
    int leaseDuration;              // +0x6FC
    ProtoUpnpCmd* cmdPtr;           // +0x700
    unsigned char idle;             // +0x704
    unsigned char enabled;          // +0x705
    unsigned char hasMapping;       // +0x706
    unsigned char spam;             // +0x707
    unsigned char udpOpen;          // +0x708
    char actionName[0x40];          // +0x709
    char bodyBuf[0x800];            // +0x749
    char recvBuf[0x4000];           // +0xF49
};

struct HeaderBuf {
    int data[64];
};

static char* ProtoUpnpFormatInt(int value) {
    ds_snzprintf(DAT_00c1e61c, sizeof(DAT_00c1e61c), "%d", value);
    return DAT_00c1e61c;
}

static const char* ProtoUpnpGetHostText(ProtoUpnpRef* ref) {
    unsigned int addr = ref->hostAddr;
    if (addr != (unsigned int)-1 && addr != 0) {
        return SocketInAddrGetText(addr);
    }
    return "";
}

static void ProtoUpnpResetRequest(ProtoUpnpRef* ref) {
    ref->errorCode = 0;
    ref->idle = 1;
    memset(ref->recvBuf, 0, sizeof(ref->recvBuf));
    if (ref->http != 0) {
        ProtoHttpControl(ref->http, 'keep', 0, 0, 0);
    }
}

static void ProtoUpnpBeginSoapRequest(ProtoUpnpRef* ref, const char* action) {
    HeaderBuf hdrBuf;
    char* hdr = (char*)&hdrBuf;
    ds_snzprintf(
        hdr,
        sizeof(hdrBuf),
        "User-Agent: Custom/1.0\r\n"
        "Content-Type: text/xml; charset=\"utf-8\"\r\n"
        "SOAPAction: \"%s#%s\"\r\n"
        "Cache-Control: no-cache\r\n",
        ref->services[ref->serviceIdx].serviceType,
        action);
    ProtoHttpControl(ref->http, 'apnd', 0, 0, hdr);
    ref->bodyLen = ds_snzprintf(
        ref->bodyBuf,
        sizeof(ref->bodyBuf),
        "<s:Envelope s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\">\r\n"
        " <s:Body>\r\n"
        "  <u:%s xmlns:u=\"%s\">\r\n",
        action,
        ref->services[ref->serviceIdx].serviceType);
    ds_strnzcpy(ref->actionName, action, sizeof(ref->actionName));
}

static void ProtoUpnpAddSoapArgument(ProtoUpnpRef* ref, const char* name, const char* value) {
    char* buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(
        buf,
        len,
        "   <%s>%s</%s>\r\n",
        name,
        value,
        name);
}

static void ProtoUpnpEndSoapRequest(ProtoUpnpRef* ref) {
    char* buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(
        buf,
        len,
        "  </u:%s>\r\n </s:Body>\r\n</s:Envelope>\r\n\r\n",
        ref->actionName);
}

static void ProtoUpnpSendSoapRequest(ProtoUpnpRef* ref) {
    if (ref->idle == 1) {
        ref->reqState = 0;
        return;
    }
    ProtoUpnpResetRequest(ref);
    ProtoHttpPost(
        ref->http,
        ref->services[ref->serviceIdx].controlUrl,
        ref->bodyBuf,
        ref->bodyLen,
        0);
}

// FUNCTION: 0x0044ADB0
int __cdecl ProtoUpnpControl(ProtoUpnpRef* ref, int select, int value, int value2, void* ptr) {
    if (select == 'abrt') {
        ref->reqState = 0;
        ref->idle = 0;
        return 0;
    }
    if (select == 'extp') {
        ref->extPort = value;
        return 0;
    }
    if (select == 'host') {
        ref->hostAddr = value;
        return 0;
    }
    if (select == 'intp') {
        ref->intPort = value;
        return 0;
    }
    if (select == 'ldur') {
        ref->leaseDuration = value;
        return 0;
    }
    if (select == 'port') {
        ref->extPort = value;
        ref->intPort = value;
        return 0;
    }
    if (select == 'spam') {
        ProtoHttpControl(ref->http, 'spam', value, 0, 0);
        ref->spam = (unsigned char)value;
        return 0;
    }
    if (ref->reqState != 0 || ref->idle != 0) {
        return -1;
    }
    if (select == 'macr') {
        if (value == 'dscg') {
            ref->cmdPtr = DAT_00ae60f8;
        } else if (value == 'addp') {
            ref->cmdPtr = DAT_00ae6138;
        } else if (value == 'test') {
            ref->cmdPtr = DAT_00ae6168;
        } else {
            ref->cmdPtr = (ProtoUpnpCmd*)ptr;
        }
        ProtoUpnpControl(ref, ref->cmdPtr->cmd, ref->cmdPtr->val1, ref->cmdPtr->val2, ref->cmdPtr->ptr);
        return 0;
    }
    if (select == 'disc') {
        memset(ref->statusText, 0, 0x6b4);
        ref->lastTick = NetTick() - 15000;
        ref->status = 0;
        ref->reqState = 1;
        return 0;
    }
    if (ref->found != 1) {
        return -1;
    }
    if (select == 'desc') {
        ds_strnzcpy(ref->actionName, "Description", sizeof(ref->actionName));
        ProtoUpnpResetRequest(ref);
        ProtoHttpGet(ref->http, ref->statusText, 0);
        ref->reqState = 2;
        return 0;
    }
    if (ref->serviceCount == 0) {
        return -1;
    }
    if (select == 'aprt') {
        if (ref->localAddr == 0) {
            ref->localAddr = NetConnStatus('addr', 0, 0, 0);
        }
        if (ref->hasMapping == 0) {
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
        } else {
            ProtoUpnpControl(ref, 'dprt', 0, 0, 0);
            if (ref->cmdPtr != 0) {
                ref->cmdPtr--;
            }
        }
        return 0;
    }
    if (select == 'dprt') {
        ProtoUpnpBeginSoapRequest(ref, "DeletePortMapping");
        ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
        ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
        ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 7;
        return 0;
    }
    if (select == 'gadr') {
        ProtoUpnpBeginSoapRequest(ref, "GetExternalIPAddress");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 5;
        return 0;
    }
    if (select == 'ggpt') {
        ProtoUpnpBeginSoapRequest(ref, "GetGenericPortMappingEntry");
        ProtoUpnpAddSoapArgument(ref, "NewPortMappingIndex", ProtoUpnpFormatInt(value));
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 6;
        return 0;
    }
    if (select == 'gprt') {
        ProtoUpnpBeginSoapRequest(ref, "GetSpecificPortMappingEntry");
        ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
        ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
        ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 6;
        return 0;
    }
    if (select == 'gvar') {
        ProtoUpnpBeginSoapRequest(ref, "QueryStateVariable");
        ProtoUpnpAddSoapArgument(ref, "varName", (const char*)ptr);
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 4;
        return 0;
    }
    if (select == 'sdsc') {
        ds_strnzcpy(ref->actionName, "ServiceDesc", sizeof(ref->actionName));
        ProtoUpnpResetRequest(ref);
        ProtoHttpGet(ref->http, ref->services[ref->serviceIdx].scpdUrl, 0);
        ref->reqState = 3;
        return 0;
    }
    return -1;
}

}
