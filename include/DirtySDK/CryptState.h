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
    unsigned int count;       // +0x00
    unsigned int partial;     // +0x04
    unsigned int state[5];    // +0x08
    unsigned char buffer[64]; // +0x1C
};
struct CryptMD5
{
    // Finalization can clear up to eight bytes past the 64-byte block.
    unsigned char buffer[72]; // +0x00
    unsigned int count;       // +0x48
    unsigned int state[4];    // +0x4C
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
