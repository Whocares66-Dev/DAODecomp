#pragma once
#include <string.h>

namespace Fesl
{
// The assignment at 0x004311F0 copies three bounded strings and the final byte.
// Every embedding (handlers 7, 8 and 10 in 0x00432E20, 0x00432A00, 0x00432150, 0x004321C0) constructs it inline
// as type 2 with empty strings.
struct LoginCredentials
{
    LoginCredentials() : type(2)
    {
        nuid[0] = 0;
        password[0] = 0;
        encryptedInfo[0] = 0;
        returnEncryptedInfo = 0;
    }
    LoginCredentials(const char *a, const char *b, const char *c, char flag); // 0x004320C0
    // 0x004320C0 without the third text, inlined by handler 11's reply (0x00435620).
    __forceinline LoginCredentials(const char *a, const char *b, char flag)
    {
        type = 2;
        if (a)
            strncpy(nuid, a, 0x80);
        else
            nuid[0] = 0;
        if (b)
            strncpy(password, b, 0x20);
        else
            password[0] = 0;
        encryptedInfo[0] = 0;
        returnEncryptedInfo = flag;
    }
    LoginCredentials &operator=(const LoginCredentials &); // 0x004311F0
    // The texts and flag are the NuLogin request's fields: ConnectionState7::NuLogin (0x00435360) keeps the
    // nuid, password, encryptedInfo and returnEncryptedInfo it sends, and ConnectionState8 (0x00435480) sends
    // the texts again as NuEntitleGame's "nuid", "password" and "encryptedInfo".
    int type;
    char nuid[0x80];           // +0x04
    char password[0x20];       // +0x84
    char encryptedInfo[0x400]; // +0xA4
    char returnEncryptedInfo;  // +0x4A4
};
} // namespace Fesl
