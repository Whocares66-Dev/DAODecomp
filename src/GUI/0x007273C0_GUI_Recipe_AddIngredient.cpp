// Candidate for 0x007273C0 GUI::Recipe::AddIngredient.
#include <windows.h>

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace GUI {
class Ingredient {
public:
    char pad0[0x100];
    Ingredient(void* a, void* b);
};

class IngredientList {
public:
    std::vector<void*>* GetAddress_0xC();
};

class Recipe {
public:
    char pad0[0xb0];
    IngredientList list;
    void AddIngredient(void* a, void* b);
};
}

// FUNCTION: 0x007273C0
void GUI::Recipe::AddIngredient(void* a, void* b)
{
    b = new GUI::Ingredient(a, b);
    this->list.GetAddress_0xC()->push_back(b);
}
