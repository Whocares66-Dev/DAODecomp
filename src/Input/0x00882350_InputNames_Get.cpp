#include <map>
#include <string>
#include "InputNames.h"


struct Elem;


// FUNCTION: 0x00882350
InputNames* InputNames::Get()
{
    static InputNames s_instance;
    return &s_instance;
}
