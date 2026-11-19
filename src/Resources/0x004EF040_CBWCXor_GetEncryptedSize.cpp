// Candidate for 0x004EF040 CBWCXor::GetEncryptedSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CBWCBase {
public:
};

class CBWCXor : public CBWCBase {
public:
    virtual bool SetKey(void* data, unsigned int length, int unused);
    virtual bool SetState(void* data, unsigned int length);
    virtual bool GetStateSize(unsigned int* out);
    virtual bool GetState(void* dest);
    virtual bool EncryptInPlace(unsigned char* buffer, unsigned int length, unsigned int* written, unsigned char* error);
    virtual bool Encrypt(const unsigned char* source, unsigned int length, unsigned char* destination, unsigned int* written, unsigned char* error);
    virtual bool unk18();
    virtual bool unk1C();
    virtual int GetEncryptedSize(unsigned int size, unsigned int* out);
};

// FUNCTION: 0x004EF040
int CBWCXor::GetEncryptedSize(unsigned int size, unsigned int* out)
{
    *out = size;
    return 1;
}
