#pragma once
// Drafted by tools/gen_headers.py for CBWCBlowFish: verify and fix; every line is from what matched files prove.
// sizeof 0x105C (allocation before ctor 0x004EF110: push 0x105C), 10 virtual slots own, 0 overrides.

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

    // Layout proven by the constructor 0x004EF110 (allocation 0x105C; vptr at +0; the state at +4 is 0x1058 bytes: GetState/SetState 0x004F1E40/0x004F1DF0 copy 0x1058 from this+4),
    // 0x004EF0B0 (two zeroed word pairs, memset 0x48 at +0x14 and 0x1000 at +0x5C), InitTables 0x004EF140 (18 pi words at +0x14) and F 0x004F1F00 (S boxes from +0x45C).
    unsigned int pair04[2];  // +0x04, set to (0,0) by 0x004EF090
    unsigned int pair0C[2];  // +0x0C, set to (0,0) by 0x004EF090
    unsigned int pArray[18];  // +0x14
    unsigned int sBox[4][256];  // +0x5C
};
typedef char CBWCBlowFish_size[sizeof(CBWCBlowFish) == 0x105C ? 1 : -1];
