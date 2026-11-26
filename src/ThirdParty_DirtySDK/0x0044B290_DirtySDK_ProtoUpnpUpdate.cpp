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
    unsigned char pad707;           // +0x707
    unsigned char udpOpen;          // +0x708
    char actionName[0x40];          // +0x709
    char bodyBuf[0x800];            // +0x749
    char recvBuf[0x4000];           // +0xF49
};

struct HeaderBuf {
    int data[64];
};

struct ProtoUdpSender {
    int data[4];
};

static char* ProtoUpnpFormatInt(int value) {
    ds_snzprintf(DAT_00c1e61c, sizeof(DAT_00c1e61c), "%d", value);
    return DAT_00c1e61c;
}

static void ProtoUpnpSendSsdpSearch(ProtoUpnpRef* ref) {
    if (ref->udpOpen == 0) {
        if (ProtoUdpOpen(ref->udp, 0) == 0) {
            ref->udpOpen = 1;
        }
    }
    ProtoUdpSend(
        ref->udp,
        "M-SEARCH * HTTP/1.1\r\n"
        "Host:239.255.255.250:1900\r\n"
        "ST:urn:schemas-upnp-org:device:WANConnectionDevice:1\r\n"
        "Man:\"ssdp:discover\"\r\n"
        "MX:3\r\n\r\n",
        0x84,
        0,
        0);
}

static int ProtoUpnpParseSsdpResponse(ProtoUpnpRef* ref, char* buf) {
    unsigned int locTag[3];
    strcpy((char*)locTag, "Location:");
    if (strncmp(buf, "HTTP", 4) != 0) {
        return 0;
    }
    if (ds_stristr((unsigned char*)buf, (unsigned char*)"urn:schemas-upnp-org:device:wanconnectiondevice") == 0) {
        return 0;
    }
    char* loc = (char*)ds_stristr((unsigned char*)buf, (unsigned char*)locTag);
    if (loc == 0) {
        return 0;
    }
    char* p = loc + 9;
    while (*p != 0 && *p < '!') {
        p++;
    }
    int i = 0;
    while (i < 0x7f && *p != 0 && *p != '\r' && *p != '\n') {
        ref->statusText[i++] = *p++;
    }
    ref->statusText[i] = 0;
    char* http = (char*)ds_stristr((unsigned char*)ref->statusText, (unsigned char*)"http");
    if (http != 0) {
        char* slash = (char*)ds_stristr((unsigned char*)http, (unsigned char*)"//");
        if (slash != 0) {
            char* end = strchr(slash + 2, '/');
            if (end != 0) {
                ds_strsubzcpy(ref->urlBase, 0x40, ref->statusText, (int)(end - ref->statusText));
            }
        }
    }
    ref->found = 1;
    ref->reqState = 0;
    return 1;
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

static int ProtoUpnpPollResponse(ProtoUpnpRef* ref) {
    ProtoHttpUpdate(ref->http);
    int res = ProtoHttpRecvAll(ref->http, ref->recvBuf, sizeof(ref->recvBuf));
    if (res > 0) {
        ref->idle = 0;
        ref->reqState = 0;
        return 1;
    }
    if (res < 0) {
        ref->idle = 0;
        ref->reqState = 0;
        return -1;
    }
    return 0;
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

static int ProtoUpnpCheckResponse(ProtoUpnpRef* ref) {
    int res = ProtoUpnpPollResponse(ref);
    if (res == 0) {
        return 0;
    }
    int code = ProtoHttpStatus(ref->http, 'code', 0, 0);
    if (code != 200) {
        if (code == 500) {
            const char* err = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:Fault.detail.UPnPError.errorCode");
            if (err != 0) {
                ref->errorCode = XmlContentGetInteger((unsigned char*)err, 0);
            }
        }
        return -1;
    }
    return res;
}

static int ProtoUpnpParseExternalAddress(ProtoUpnpRef* ref) {
    const char* xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetExternalIPAddressResponse");
    if (xml != 0) {
        ref->extAddr = XmlContentGetAddress((unsigned char*)xml, 0);
        if (ref->extAddr == 0) {
            const char* sub = XmlFind(xml, ".NewExternalIPAddress");
            if (sub != 0) {
                ref->extAddr = XmlContentGetAddress((unsigned char*)sub, 0);
            }
        }
    }
    return (ref->extAddr != 0) ? 0 : -1;
}

static void ProtoUpnpParsePortMappingEntry(ProtoUpnpRef* ref) {
    const char* xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetSpecificPortMappingEntryResponse");
    if (xml != 0) {
        const char* sub = XmlFind(xml, ".NewInternalClient");
        if (sub != 0) {
            ref->mapClient = XmlContentGetAddress((unsigned char*)sub, 0);
        }
        sub = XmlFind(xml, ".NewInternalPort");
        if (sub != 0) {
            ref->mapPort = XmlContentGetInteger((unsigned char*)sub, 0);
        }
        sub = XmlFind(xml, ".NewEnabled");
        if (sub != 0) {
            ref->mapEnabled = (unsigned char)XmlContentGetInteger((unsigned char*)sub, 0);
        }
        memset(ref->mapDesc, 0, sizeof(ref->mapDesc));
        sub = XmlFind(xml, ".NewPortMappingDescription");
        if (sub != 0) {
            XmlContentGetString(sub, (unsigned char*)ref->mapDesc, sizeof(ref->mapDesc), (const unsigned char*)"");
        }
    }
}

static __forceinline void ProtoUpnpRequestExternalAddress(ProtoUpnpRef* ref) {
    if (ref->reqState == 0 && ref->idle == 0 && ref->found == 1 && ref->serviceCount != 0) {
        ProtoUpnpBeginSoapRequest(ref, "GetExternalIPAddress");
        ProtoUpnpEndSoapRequest(ref);
        ProtoUpnpSendSoapRequest(ref);
        ref->reqState = 5;
    }
}

static __forceinline void ProtoUpnpAddPortMapping(ProtoUpnpRef* ref) {
    if (ref->reqState == 0 && ref->idle == 0 && ref->found == 1 && ref->serviceCount != 0) {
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
    }
}

void ProtoUpnpDummyCaller(ProtoUpnpRef* ref, const char* arg) {
    ProtoUpnpBeginSoapRequest(ref, "DeletePortMapping");
    ProtoUpnpAddSoapArgument(ref, "NewRemoteHost", ProtoUpnpGetHostText(ref));
    ProtoUpnpAddSoapArgument(ref, "NewExternalPort", ProtoUpnpFormatInt(ref->extPort));
    ProtoUpnpAddSoapArgument(ref, "NewProtocol", "UDP");
    ProtoUpnpAddSoapArgument(ref, "NewVariableName", arg);
    ProtoUpnpEndSoapRequest(ref);
    ProtoUpnpSendSoapRequest(ref);
}

// FUNCTION: 0x0044B290
void __cdecl ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUdpSender sender;
    unsigned int tick = NetTick();
    int res;

    if (ref->reqState == 0 && ref->cmdPtr != 0) {
        ProtoUpnpCmd* cmd = ++ref->cmdPtr;
        int sel = cmd->cmd;
        if (sel != 0) {
            ProtoUpnpControl(ref, sel, cmd->val1, cmd->val2, cmd->ptr);
        } else {
            ref->cmdPtr = 0;
        }
    }

    if (ref->reqState == 1) {
        if ((int)(tick - ref->lastTick) >= 15000) {
            ProtoUpnpSendSsdpSearch(ref);
            ref->lastTick += 15000;
        }
        ProtoUdpUpdate(ref->udp);
        res = ProtoUdpRecv(ref->udp, ref->recvBuf, 0x400, &sender);
        if (res > 0) {
            ref->recvBuf[res] = 0;
            ProtoUpnpParseSsdpResponse(ref, ref->recvBuf);
            ref->status |= 1;
        }
    }

    if (ref->reqState == 2) {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0) {
            if (ProtoUpnpParseDeviceDescription(ref) >= 0) {
                ref->status |= 2;
            } else {
                ref->reqState = 0;
            }
        } else if (res < 0) {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 3) {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0) {
        } else if (res < 0) {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 4) {
        res = ProtoUpnpPollResponse(ref);
        if (res > 0) {
        } else if (res < 0) {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 5) {
        res = ProtoUpnpCheckResponse(ref);
        if (res > 0) {
            if (ProtoUpnpParseExternalAddress(ref) >= 0) {
                ref->status |= 4;
            } else if (ref->serviceIdx < ref->serviceCount - 1) {
                ref->serviceIdx++;
                ProtoUpnpRequestExternalAddress(ref);
            }
        } else if (res < 0) {
            ref->reqState = 0;
        }
    }

    if (ref->reqState == 6) {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0) {
            if (res > 0) {
                ProtoUpnpParsePortMappingEntry(ref);
                ref->hasMapping = 1;
            } else {
                if (ref->errorCode == 0x2ca) {
                    ref->hasMapping = 0;
                } else if (ref->errorCode == 0x1f5) {
                    ref->hasMapping = 0;
                } else {
                    ref->reqState = 0;
                }
            }
        }
    }

    if (ref->reqState == 7) {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0) {
            if (res > 0) {
                ref->status |= 0x10;
                ref->hasMapping = 0;
            } else {
                if (ref->errorCode == 0x2ca) {
                    ref->hasMapping = 0;
                } else {
                    ref->reqState = 0;
                }
            }
        }
    }

    if (ref->reqState == 8) {
        res = ProtoUpnpCheckResponse(ref);
        if (res != 0) {
            if (res > 0) {
                ref->status |= 8;
            } else {
                if (ref->errorCode == 0x2cc) {
                    ref->reqState = 0;
                    return;
                }
                if (ref->errorCode == 0x2d5) {
                    ref->leaseDuration = 0;
                } else if (ref->errorCode == 0x2d6) {
                    ref->hostAddr = 0;
                } else if (ref->leaseDuration != 0) {
                    ref->leaseDuration = 0;
                } else if (ref->hostAddr != 0) {
                    ref->hostAddr = 0;
                } else {
                    ref->reqState = 0;
                    return;
                }
                ProtoUpnpAddPortMapping(ref);
            }
        }
    }
}

}
