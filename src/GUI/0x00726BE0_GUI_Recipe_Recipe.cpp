#include "CResRef.h"
#include "GUI/Recipe.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#include "ECBase/ECString.h"

#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace GUI { class Ingredient; }

#pragma pack(push, 1)
#pragma pack(pop)
struct RecipeResRefStorage { unsigned char pad0, pad1, pad2; CResRef value; __forceinline RecipeResRefStorage(const ECBase::ECString& s) : value(s) {} };
namespace ItemTemplate {
void ReadDisplay(CResRef*,void*,void*,void*,void*);
}
namespace GUI {
using namespace SmartData;
}
// The original invokes the vector count constructor and cleanup out of line.
template<> std::vector<GUI::Ingredient*>::vector(size_type);
template<> void std::vector<GUI::Ingredient*>::_Tidy();

// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id, unsigned type, unsigned skill, const ECBase::ECString& name,
                    const ECBase::ECString& product)
    : a58(id), a68(type), a78(skill), a88(name), list(&std::vector<Ingredient*>(0)),
      aCC(product), aF4(ECBase::ECString()), a11C(ECBase::ECString()), a144(ECBase::ECString()),
      a16C(0), a17C(false) {
    RegisterMember(L"ID", &a58);
    RegisterMember(L"Type", &a68);
    RegisterMember(L"Skill", &a78);
    RegisterMember(L"Name", &a88);
    RegisterMember(L"Ingredients", &list);
    RegisterMember(L"ProductResRef", &aCC);
    RegisterMember(L"ProductName", &aF4);
    RegisterMember(L"ProductIcon", &a11C);
    RegisterMember(L"ProductDescription", &a144);
    RegisterMember(L"ProductAbilityID", &a16C);
    RegisterMember(L"HaveAllIngredients", &a17C);

    RecipeResRefStorage ref(product);
    ItemTemplate::ReadDisplay(&ref.value, aF4.GetAddress_0xC(), a11C.GetAddress_0xC(),
                              a144.GetAddress_0xC(), a16C.GetAddress_0xC());
}


