#include "GASKeyAsObject/KeyListener.h"

// From src/ThirdParty_Scaleform/0x009341E0_FUN_009341E0.cpp
// FUNCTION: 0x009341E0
void GASKeyAsObject::KeyListener::Update(int a, UByte b, UInt32 c) {
  ListenerData *target = data;
  target->value48 = a;
  target->value4C = b;
  target->value50 = c;
}

// From src/ThirdParty_Scaleform/0x00938FB0_FUN_00938FB0.cpp
// FUNCTION: 0x00938FB0
void GASKeyAsObject::KeyListener::OnKeyDown(GASStringContext *a, int b, UByte c,
                                            UInt32 d) {
  unk10->FUN((int)a, b, c, d, 0x40);
}

// From src/ThirdParty_Scaleform/0x00938FE0_FUN_00938FE0.cpp
// FUNCTION: 0x00938FE0
void GASKeyAsObject::KeyListener::OnKeyUp(GASStringContext *a, int b, UByte c,
                                          UInt32 d) {
  unk10->FUN((int)a, b, c, d, 0x80);
}

GASKeyAsObject::KeyListener::KeyListener() {}
