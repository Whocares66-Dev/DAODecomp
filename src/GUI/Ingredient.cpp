#include "GUI/Ingredient.h"

// Ingredient declares no destructor: the compiler-generated one (no vftable
// stores, as in the exe) is emitted here.

// FUNCTION: 0x00726200 GUI::Ingredient::~Ingredient
void EmitIngredientDestructor(GUI::Ingredient *object)
{
    object->GUI::Ingredient::~Ingredient();
}
