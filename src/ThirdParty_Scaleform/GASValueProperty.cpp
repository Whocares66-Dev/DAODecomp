#include "../../include/GASValueProperty.h"

// Initializes the reference-counted property and its two values.
// FUNCTION: 0x00982E60
GASValueProperty::GASValueProperty(int* param1, int* param2) {
 value1.FUN_00980E00((int)param1, 0);
 value2.FUN_00980E00((int)param2, 0);
}
