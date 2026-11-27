#include "SmartData/TokenStringNotifier.h"

namespace Messages {
void Send(void *a, void *b);
}

namespace SmartData {
class Pending {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Release(int flag);
};
} // namespace SmartData

// From src/Data/0x005C75A0_SmartData_TokenStringNotifier_Notify.cpp
// FUNCTION: 0x005C75A0
void SmartData::TokenStringNotifier::UpdateValue() {
  Messages::Send(unk44, unk48);
}

// From
// src/Data/0x005C76E0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C76E0
SmartData::TokenStringNotifier::~TokenStringNotifier() {
  if (unk44) {
    unk44->Release(1);
  }
}

// From
// src/Data/0x005C7CB0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C7CB0
SmartData::TokenStringNotifier::TokenStringNotifier(void *path, void *arg2,
                                                    void *arg3)
    : TokenStringObserver(path, 0.0f) {
  unk44 = static_cast<Pending *>(arg2);
  unk48 = arg3;
}
