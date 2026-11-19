class CBWCBase {
public:
};

class CBWCBlowFish : public CBWCBase {
public:
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual bool SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Decrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual int GetDecryptedSize(unsigned int size, unsigned int* out);
};

// FUNCTION: 0x004F1EE0
int CBWCBlowFish::GetDecryptedSize(unsigned int size, unsigned int* out)
{
    if ((size & 7) != 0) {
        return 0;
    }
    *out = size;
    return 1;
}
