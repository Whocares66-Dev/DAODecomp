#pragma once
#include <string.h>
class CBWCBase
{
  public:
    CBWCBase()
    {
    }
    virtual int SetKey(void *key, unsigned int length, unsigned char *status) = 0;
    virtual int SetState(void *data, unsigned int length) = 0;
    virtual int GetStateSize(unsigned int *out) = 0;
    virtual int GetState(void *dest) = 0;
    virtual int EncryptInPlace(unsigned char *data, unsigned int length, unsigned int *written,
                               unsigned char *status) = 0;
    virtual int Encrypt(unsigned char *src, unsigned int length, unsigned char *dest, unsigned int *written,
                        unsigned char *status) = 0;
    virtual int DecryptInPlace(unsigned char *data, unsigned int length, unsigned int *written,
                               unsigned char *status) = 0;
    virtual int Decrypt(unsigned char *src, unsigned int length, unsigned char *dest, unsigned int *written,
                        unsigned char *status) = 0;
    virtual int GetEncryptedSize(unsigned int size, unsigned int *out) = 0;
    virtual int GetDecryptedSize(unsigned int size, unsigned int *out) = 0;
};
class CBWCXor : public CBWCBase
{
  public:
    virtual int SetKey(void *key, unsigned int length, unsigned char *status); // 0x004EEED0
    virtual int SetState(void *data, unsigned int length);                     // 0x004EEEF0
    virtual int GetStateSize(unsigned int *out);                               // 0x004EEF40
    virtual int GetState(void *dest);                                          // 0x004EEF60
    virtual int EncryptInPlace(unsigned char *data, unsigned int length, unsigned int *written,
                               unsigned char *status); // 0x004EEFE0
    virtual int Encrypt(unsigned char *src, unsigned int length, unsigned char *dest, unsigned int *written,
                        unsigned char *status); // 0x004EEF80
    virtual int DecryptInPlace(unsigned char *data, unsigned int length, unsigned int *written,
                               unsigned char *status); // 0x004EEFE0
    virtual int Decrypt(unsigned char *src, unsigned int length, unsigned char *dest, unsigned int *written,
                        unsigned char *status);                         // 0x004EEF80
    virtual int GetEncryptedSize(unsigned int size, unsigned int *out); // 0x004EF040
    virtual int GetDecryptedSize(unsigned int size, unsigned int *out); // 0x004EF040
    unsigned char key[0x100];                                           // +0x04: the XOR key bytes
    unsigned int keyLimit; // +0x104: key length; the keystream index wraps once it passes it
    CBWCXor();

  private:
    int GetSize(unsigned int size, unsigned int *out);
    __forceinline int XorInPlace(unsigned char *buf, unsigned int length, unsigned int *written, unsigned char *error);
    __forceinline int XorBuffer(unsigned char *src, unsigned int length, unsigned char *dst, unsigned int *written,
                                unsigned char *error);
};
