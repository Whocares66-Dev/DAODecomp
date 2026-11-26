#include "SmartData/ObserverNotification.h"
namespace SmartData {
struct NoMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; 
template<class T, class L, class S, class N> class Attribute {
public:
 virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void Set(T);
 T* Get();
 int pad[3];
};
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int unk0; T* begin; T* end; T* capacity;
 unsigned size() const { return begin == 0 ? 0 : end - begin; }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 T* At(unsigned i) { if (i < size()) return &std::vector<T>::operator[](i); return &s_default; }
};
}
namespace GUI {
class HighlightInfo {
public:
 char pad0[0x58];
 SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool58;
 SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrInt68;
};
class DragonAgeGUISystem {
public:
 char pad0[0x1b4];
 SmartData::Attribute<ECBase::ECDynArray<HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b4;
 void SetGuiHighlight(unsigned index, bool highlight, int arg);
};
}
// FUNCTION: 0x0060EA60
void GUI::DragonAgeGUISystem::SetGuiHighlight(unsigned index, bool highlight, int arg) {
 ECBase::ECDynArray<HighlightInfo*>* view = attr1b4.Get();
 if (index < view->size()) {
  (*view->At(index))->attrBool58.Set(highlight);
  (*view->At(index))->attrInt68.Set(arg);
  attr1b4.vf24();
 }
}

