#pragma once

namespace DirtySDK
{

struct CryptArc4
{
    unsigned char state[256];
    unsigned char walk;
    unsigned char swap;
};
struct CryptSha1
{
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
    unsigned int buffer[16];
};
struct CryptMD5
{
    unsigned int buffer[0x48 / sizeof(unsigned int)];
    unsigned int count;
    unsigned int state[4];
};
struct CryptRSA
{
    int modLen;                // +0x000
    int expLen;                // +0x004
    unsigned char data[0x400]; // +0x008
    unsigned char mod[0x101];  // +0x408
    unsigned char exp[0x100];  // +0x509
};

} // namespace DirtySDK
