#pragma once

#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK
{

struct ProtoSSLRef;

struct ProtoHttpRef
{
    ProtoSSLRef *ssl;
    void (*customHdrCb)(ProtoHttpRef *, char *, int, const char *, int, void *);
    void *customHdrUser;
    int memGroup;
    int port;
    int secure;
    int state;
    int hdrCode;
    unsigned lastModified;
    int postSize;
    int headSize;
    int bodySize;
    int recvSize;
    char *inpBuf;
    int inpMax;
    int inpOff;
    int inpLen;
    int bodyRcvd;
    int chunkLen;
    int numRedirect;
    int maxRedirect;
    char *locHdr;
    unsigned timeout;
    unsigned deadline;
    int keepAlive;
    int keepAliveCfg;
    char hdrBuf[0x400];
    char reqHdrBuf[0x400];
    char appendHdr[0x400];
    char host[0x100];
    unsigned char timedOut;
    unsigned char chunked;
    unsigned char headOnly;
    unsigned char closeConn;
    unsigned char verbosity;
    unsigned char version;
    unsigned char isHttp10;
    unsigned char compact;
    unsigned char infoResp;
};

} // namespace DirtySDK
