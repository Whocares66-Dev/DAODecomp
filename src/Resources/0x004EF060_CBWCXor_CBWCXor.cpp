// best attempt, score 8 (0 = match), Claude Haiku 5.5: Score 8: 0 bytes differ (constructor body matches exactly: vftable store, body-size store, memset(&body,0,0x100)). Remaining 2 reference problems are vtable slot names only: the skeleton lists duplicate overloads at slots 6/7 (0x18 = Encrypt 0x4eef80, 0x1C = EncryptInPlace 0x4eefe0), and the checker reports the names wrong for those slots. Using int-suffixed overloads to keep slot count gives the same result, since the checker matches names by lookup. Suspect the skeleton's slot 6/7 names are swapped or duplicated (the matched GetState/GetEncryptedSize files use unk18/unk1C, which the checker also flags). NAME-ish: CBWCXor vtable slots 0x18/0x1C/0x24 need the correct names (Encrypt/EncryptInPlace/GetEncryptedSize), which are only expressible via overloads that the skeleton lacks.
#include <string.h>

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
    virtual bool Encrypt(const unsigned char* source, unsigned int length, unsigned char* destination, unsigned int* written, unsigned char* error, int);
    virtual bool EncryptInPlace(unsigned char* buffer, unsigned int length, unsigned int* written, unsigned char* error, int);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out);
    virtual bool GetEncryptedSize(unsigned int size, unsigned int* out, int);
    int body[0x40];
    unsigned int unk104;
    CBWCXor();
};

// FUNCTION: 0x004EF060
CBWCXor::CBWCXor()
{
    unk104 = 0x100;
    memset(&body, 0, 0x100);
}
