#include "GASEnvironment.h"
#include <new>
// This header carries a separate, minimal environment declaration.
namespace object_interface_header {
#include "GASObjectInterface.h"
}
using object_interface_header::GASValue;

// The verified interface has no declaration for this additional helper.
class GASObjectInterface_00931810
    : public object_interface_header::GASObjectInterface {
public:
  GASValue *FUN_00931810(GASValue *, GASEnvironment *);
};

// Retrieves a value through the object interface and converts it to the output.
// FUNCTION: 0x00931810
GASValue *GASObjectInterface_00931810::FUN_00931810(GASValue *out,
                                                    GASEnvironment *env) {
  GASValue value;
  char *name = *reinterpret_cast<char **>(env) + 0x124;
  value.type = 0;
  if (vf13(reinterpret_cast<object_interface_header::GASEnvironment *>(env),
           name, &value))
    value.FUN_00983020(out, 0);
  else
    out->FUN_00980BA0(0, 0);
  if (value.type >= 5)
    value.FUN_00983360();
  return out;
}
