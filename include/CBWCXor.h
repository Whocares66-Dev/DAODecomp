#pragma once
#include <string.h>
class CBWCBase {
public:
    virtual int SetKey(void*, unsigned int, int);
    virtual int SetState(void*, unsigned int);
    virtual int GetStateSize(unsigned int*);
    virtual int GetState(void*);
    virtual int EncryptInPlace(unsigned char*, unsigned int, unsigned int*, unsigned char*);
    virtual int Encrypt(const unsigned char*, unsigned int, unsigned char*, unsigned int*, unsigned char*);
};
class CBWCXor : public CBWCBase {
public:
    virtual int SetKey(void*, unsigned int, int);
    virtual int SetState(void*, unsigned int);
    virtual int GetStateSize(unsigned int*);
    virtual int GetState(void*);
    virtual int EncryptInPlace(unsigned char*, unsigned int, unsigned int*, unsigned char*);
    virtual int Encrypt(const unsigned char*, unsigned int, unsigned char*, unsigned int*, unsigned char*);
    virtual bool EncryptInPlace(unsigned char*, unsigned int, unsigned int*, unsigned char*, int);
    virtual bool Encrypt(const unsigned char*, unsigned int, unsigned char*, unsigned int*, unsigned char*, int);
    virtual int GetEncryptedSize(unsigned int, unsigned int*);
    virtual bool GetEncryptedSize(unsigned int, unsigned int*, int);
    int body[64];
    unsigned int unk104;
    CBWCXor();
};
