#include <string.h>

class CBWCBase {
public:
};

class CBWCXor : public CBWCBase {
public:
    virtual bool SetKey(void* data, unsigned int length, int unused);
    virtual bool SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual int GetState(void* dest);
    virtual bool EncryptInPlace(unsigned char* buffer, unsigned int length, unsigned int* written, unsigned char* error);
    virtual bool Encrypt(const unsigned char* source, unsigned int length, unsigned char* destination, unsigned int* written, unsigned char* error);
    virtual bool unk18();
    virtual bool unk1C();
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool unk24();
    int body[0x40];
    unsigned int unk104;
};

// FUNCTION: 0x004EEF60
int CBWCXor::GetState(void* dest)
{
    memcpy(dest, &body, unk104);
    return 1;
}
