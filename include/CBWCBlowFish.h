#pragma once
// Drafted by tools/gen_headers.py for CBWCBlowFish: verify and fix; every line is from what matched files prove.
// sizeof 0x4 (structs.csv / matched files), 10 virtual slots own, 0 overrides.

#include <stddef.h>

class CBWCBlowFish {  // RTTI base CBWCBase has no truthful header (CBWCXor.h declares a 6-slot stand-in); its 10 slots are declared here
public:
    virtual int SetKey(void* key, unsigned int keyLength, unsigned char* status);  // new slot 0, 0x004F23B0
    virtual int SetState(void* data, unsigned int length);  // new slot 1, 0x004F1DF0
    virtual int GetStateSize(unsigned int* out);  // new slot 2, 0x004F1E20
    virtual int GetState(void* dest);  // new slot 3, 0x004F1E40
    virtual int EncryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);  // new slot 4, 0x004F21F0
    virtual int Encrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);  // new slot 5, 0x004F2150
    virtual int DecryptInPlace(void* data, unsigned int length, unsigned int* doneLength, unsigned char* status);  // new slot 6, 0x004F2320
    virtual int Decrypt(void* src, unsigned int length, void* dest, unsigned int* outLength, unsigned char* status);  // new slot 7, 0x004F2280
    virtual int GetEncryptedSize(unsigned int size, unsigned int* out);  // new slot 8, 0x004F1EB0
    virtual int GetDecryptedSize(unsigned int size, unsigned int* out);  // new slot 9, 0x004F1EE0
    CBWCBlowFish();  // 0x004EF110
    unsigned int DecryptBlock(void* block);  // 0x004F2030
    void EncryptBlock(void* block);  // 0x004F1F60
    unsigned int F(unsigned int word);  // 0x004F1F00
    static void __stdcall LoadBlock(unsigned char* src, void* block);  // 0x004F1E60
    bool InitTables();  // 0x004EF140

};
typedef char CBWCBlowFish_size[sizeof(CBWCBlowFish) == 0x4 ? 1 : -1];
