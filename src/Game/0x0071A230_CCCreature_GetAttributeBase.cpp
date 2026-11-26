#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Stub.h"
class CCreatureAttribute { public: int pad0[0x58/4]; Stub value; };
class CCCreature { public: int pad0[0x528/4]; Stub attributes; float GetAttributeBase(unsigned int index); };
// FUNCTION: 0x0071A230
float CCCreature::GetAttributeBase(unsigned int index) {
 ECBase::ECDynArray<CCreatureAttribute*>* list = (ECBase::ECDynArray<CCreatureAttribute*>*)attributes.GetAddress_0xC();
 return (*list)[index]->value.GetFloat_0xC();
}

