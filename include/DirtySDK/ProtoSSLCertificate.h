#pragma once

namespace DirtySDK
{
struct CertIdent
{
    char country[0x20];
    char state[0x20];
    char city[0x20];
    char org[0x20];
    char unit[0x20];
    char common[0x20];
};

struct ProtoSSLCert
{
    int pad00;                      // +0x000
    CertIdent issuer;               // +0x004
    CertIdent subject;              // +0x0C4
    char goodFrom[0x20];            // +0x184
    char goodTill[0x20];            // +0x1A4
    int serialSize;                 // +0x1C4
    unsigned char serialData[0x20]; // +0x1C8
    int sigType;                    // +0x1E8
    int sigSize;                    // +0x1EC
    unsigned char sigData[0x100];   // +0x1F0
    int keyType;                    // +0x2F0
    char pad2F4[0x40];              // +0x2F4
    int keySize;                    // +0x334
    unsigned char keyData[0x100];   // +0x338
    int keyModSize;                 // +0x438
    unsigned char keyModData[0x84]; // +0x43C
    int keyExpSize;                 // +0x4C0
    unsigned char keyExpData[0x84]; // +0x4C4
};

struct CertKey
{
    const char *country;
    const char *state;
    const char *city;
    const char *org;
    const char *unit;
    const char *common;
    const unsigned char *modulus;
    int modulusLen;
    unsigned char exponent[4];
};

extern const CertKey g_sslTrustedCertificates[5];

} // namespace DirtySDK
