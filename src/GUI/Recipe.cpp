#include "GUI/Recipe.h"
#include "GUI/Ingredient.h"

template <>
void std::vector<GUI::Ingredient *>::push_back(GUI::Ingredient *const &);

#include "CResRef.h"
#include "ItemTemplate.h"

namespace {
struct RecipeResourceName {
  unsigned char padding0, padding1, padding2;
  CResRef value;

  __forceinline explicit RecipeResourceName(const ECBase::ECString &name)
      : value(name) {}
};
} // namespace

// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id, unsigned type, unsigned skill, void *name,
                    void *product)
    : a58(id), a68(type), a78(skill),
      a88(*static_cast<const ECBase::ECString *>(name)),
      list(ECBase::ECDynArray<Ingredient *>(0)),
      aCC(*static_cast<const ECBase::ECString *>(product)),
      aF4(ECBase::ECString()), a11C(ECBase::ECString()),
      a144(ECBase::ECString()), a16C(0), a17C(false) {
  AddNamedMember(L"ID", &a58);
  AddNamedMember(L"Type", &a68);
  AddNamedMember(L"Skill", &a78);
  AddNamedMember(L"Name", &a88);
  AddNamedMember(L"Ingredients", &list);
  AddNamedMember(L"ProductResRef", &aCC);
  AddNamedMember(L"ProductName", &aF4);
  AddNamedMember(L"ProductIcon", &a11C);
  AddNamedMember(L"ProductDescription", &a144);
  AddNamedMember(L"ProductAbilityID", &a16C);
  AddNamedMember(L"HaveAllIngredients", &a17C);

  RecipeResourceName resourceName(
      *static_cast<const ECBase::ECString *>(product));
  ItemTemplate::ReadDisplay(&resourceName.value, aF4.GetValueAddress(),
                            a11C.GetValueAddress(), a144.GetValueAddress(),
                            a16C.GetValueAddress());
}

// FUNCTION: 0x00727290
GUI::Recipe::~Recipe() { list.GetValueAddress()->DestroyAll(false); }

// FUNCTION: 0x007273C0
void GUI::Recipe::AddIngredient(void *name, void *count) {
  count = new Ingredient(*static_cast<const std::wstring *>(name),
                         reinterpret_cast<int>(count));
  list.GetValueAddress()->push_back(
      reinterpret_cast<Ingredient *const &>(count));
}
