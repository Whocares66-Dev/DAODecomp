#pragma once
// DirtySDK Crypt: ARC4, SHA-1, MD5 and the RSA/bignum helpers used by ProtoSSL.
// All __cdecl unless marked. Read from the exe; the signatures were read from
// the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (LTCG register conventions) cannot be
// declared in C++; they are listed at the end.

namespace DirtySDK {

struct CryptArc4;
struct CryptSha1;
struct CryptMD5;
struct CryptRSA;

void __cdecl CryptArc4Init(CryptArc4 *state, const unsigned char *key,
                           int keyLength, int iterations); // 0x0044F010
void __cdecl CryptArc4Apply(CryptArc4 *state, unsigned char *data,
                            int length);    // 0x0044F0B0
void __cdecl CryptSha1Init(CryptSha1 *ctx); // 0x004505A0
void __cdecl CryptSha1Update(CryptSha1 *ctx, const void *data,
                             unsigned int length); // 0x004505E0
void __cdecl CryptSha1Final(CryptSha1 *ctx, unsigned char *out,
                            int length);  // 0x00450690
void __cdecl CryptMD5Init(CryptMD5 *ctx); // 0x00450E40
void __cdecl CryptMD5Update(CryptMD5 *ctx, const void *data,
                            int length);                          // 0x00450E70
void __cdecl CryptMD5Final(CryptMD5 *ctx, void *out, int length); // 0x00450F20
void __cdecl CryptRSAInit(CryptRSA *state, const void *modulus,
                          int modulusLength, const void *exponent,
                          int exponentLength); // 0x00451640
void __cdecl CryptRSAInitMaster(CryptRSA *state, const void *secret,
                                int length); // 0x004516A0
void __cdecl CryptRSAInitSignature(CryptRSA *state, const void *data,
                                   unsigned int length); // 0x00451730
void __cdecl CryptRSAEncrypt(CryptRSA *state);           // 0x00451740

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x00450390 CryptSha1ToBytes (eax,edi)
//   0x004503E0 CryptSha1ProcessBlock (eax)
//   0x00451030 CryptBigAdd (eax,ecx,edx)
//   0x00451080 CryptBigSub (eax,edx,ecx)
//   0x004510D0 CryptBigModMul (edi)
//   0x004511F0 CryptBigFromBytes (edx,eax,ecx)

} // namespace DirtySDK
