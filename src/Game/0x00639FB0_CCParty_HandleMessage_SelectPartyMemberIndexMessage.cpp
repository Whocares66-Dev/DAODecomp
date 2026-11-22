#include "SelectPartyMemberIndexMessage.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* capacity;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 T& operator[](unsigned int i) {
  if (i < this->size()) return std::vector<T>::operator[](i);
  return s_default;
 }
};
}namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[3];
    T value;
    __declspec(noinline) T* Get() { return &value; }
};
}
class CCParty {
public:
    int pad0[0xc8/4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > members;
    void Select(unsigned int id, bool add);
    bool HandleMessage_SelectPartyMemberIndexMessage(SelectPartyMemberIndexMessage* msg);
};
// FUNCTION: 0x00639FB0
bool CCParty::HandleMessage_SelectPartyMemberIndexMessage(SelectPartyMemberIndexMessage* msg)
{
    unsigned short index = msg->unk4;
    ECBase::ECDynArray<unsigned int>* array = members.Get();
    if (index < array->size())
        Select((*array)[index], reinterpret_cast<bool&>(msg->unk6));
    return true;
}

