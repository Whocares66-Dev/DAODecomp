#include "../../include/ArrayItemIteratorImpl.h"
namespace SmartData { class Attribute { public: int pad0[3]; int unkC; int Get(); }; }
class CCItem { public: int unk0; SmartData::Attribute field_0x4; };
// FUNCTION: 0x00764200
void ArrayItemIteratorImpl::Next() { unk14 += 1; }
// FUNCTION: 0x00764210
void ArrayItemIteratorImpl::Previous() { unk14 -= 1; }
// FUNCTION: 0x00764250
CCItem* ArrayItemIteratorImpl::Current() { return items[index]; }
// FUNCTION: 0x00764280
int ArrayItemIteratorImpl::CurrentId() { return items[index]->field_0x4.Get(); }
// FUNCTION: 0x007642C0
int ArrayItemIteratorImpl::IsValid() { return index < items.size(); }
// FUNCTION: 0x00764480
ArrayItemIteratorImpl::~ArrayItemIteratorImpl() {}
// FUNCTION: 0x007644A0
ArrayItemIteratorImpl::ArrayItemIteratorImpl(void* itemArray) : items(*static_cast<ECBase::ECDynArray<CCItem*>*>(itemArray)) { index = 0; }
