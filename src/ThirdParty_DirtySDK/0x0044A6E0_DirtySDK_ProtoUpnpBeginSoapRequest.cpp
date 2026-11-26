#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoUpnpService {
    char serviceType[0x40];
    char scpdUrl[0x80];
    char controlUrl[0x80];
};

struct ProtoUpnpRef {
    char pad00[0x0c];
    ProtoHttpRef* http;           // 0x0c
    char pad10[0x1c];
    int serviceIdx;               // 0x2c
    char pad30[0x1b4];
    ProtoUpnpService services[4]; // 0x1e4
    int reqState;                 // 0x6e4
    int bodyLen;                  // 0x6e8
    char pad6ec[0x1d];
    char actionName[0x40];        // 0x709
    char bodyBuf[0x800];          // 0x749
};

struct HeaderBuf {
    int data[64];
};

// FUNCTION: 0x0044A6E0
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

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpBeginSoapRequest(ref, "AddPortMapping");
    ProtoUpnpBeginSoapRequest(ref, "DeletePortMapping");
}

}
