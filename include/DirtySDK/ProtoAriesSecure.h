#pragma once

#include "DirtySDK/Crypt.h"
#include "DirtySDK/CryptState.h"

namespace DirtySDK {

struct ProtoAriesSecureState {
  int enabled;
  int received;
  CryptArc4 recv;
  CryptArc4 send;
};

int __cdecl ProtoAriesGetSecureState(const unsigned int *key,
                                     unsigned int *keyOut,
                                     unsigned int *ticketOut); // 0x0044ED70
int __cdecl ProtoAriesSecureInit(ProtoAriesSecureState *state,
                                 const unsigned char *key); // 0x0044EDB0
void __cdecl ProtoAriesSecureDecrypt(ProtoAriesSecureState *state, void *data,
                                     int length); // 0x0044EE00
int __cdecl ProtoAriesSecureVerify(ProtoAriesSecureState *state,
                                   unsigned char *data, int size); // 0x0044EE30
int __cdecl ProtoAriesSecureStrip(ProtoAriesSecureState *state,
                                  int length); // 0x0044EF40
int __cdecl ProtoAriesSecureGrow(ProtoAriesSecureState *state,
                                 int length); // 0x0044EF70
int __cdecl ProtoAriesSecureSign(ProtoAriesSecureState *state,
                                 const void *message,
                                 int capacity); // 0x0044EF90
void __cdecl ProtoAriesSecureEncrypt(ProtoAriesSecureState *state,
                                     unsigned char *data,
                                     int length); // 0x0044EFF0

} // namespace DirtySDK
