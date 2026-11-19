// Candidate for 0x004F1E20 CBWCBlowFish::GetStateSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CBWCBase {
public:
};

class CBWCBlowFish : public CBWCBase {
public:
    virtual bool SetKey(void* key, unsigned int keyLength, unsigned char* status);
    virtual bool SetState(void* data, unsigned int length);
    virtual int GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);
    virtual bool DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);
    virtual bool Decrypt(void* source, unsigned int length, void* destination, unsigned int* doneLength, unsigned char* status);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetDecryptedSize(unsigned int size, unsigned int* out);
};

// FUNCTION: 0x004F1E20
int CBWCBlowFish::GetStateSize(unsigned int* out)
{
    *out = 0x1058;
    return 1;
}
