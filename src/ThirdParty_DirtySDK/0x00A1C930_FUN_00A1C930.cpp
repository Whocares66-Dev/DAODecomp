#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct LockerApi {
    char pad00[0x62e9c];
    int error;          // 0x62e9c
    char pad62ea0[0x44];
    char xmlBuf[0x20000]; // 0x62ee4
};

// Parses the LOCKER XML root tag and extracts the error attribute into api->error,
// optionally returning the LOCKER node pointer via ppXml.
// FUNCTION: 0x00A1C930
static int FUN_00A1C930(LockerApi* api, const char** ppXml) {
    const char* xml = XmlFind(api->xmlBuf, "LOCKER");
    if (xml == 0) {
        api->error = 1;
        return 1;
    }
    if (ppXml != 0) {
        *ppXml = xml;
    }
    api->error = XmlAttribGetInteger(xml, "error", 1);
    return api->error;
}

int LockerApiCheckError_Caller(LockerApi* api, const char** ppXml) {
    return FUN_00A1C930(api, ppXml);
}

}
