#include <new>
struct GFxEditTextCharacterDef;
struct GFxLogConstants {
  int value;
  GFxLogConstants(const GFxLogConstants &o) throw() : value(o.value) {}
};
struct GFxEditTextCharacter {
  GFxEditTextCharacter(GFxEditTextCharacterDef *, int, int *,
                       GFxLogConstants) throw();
};
struct GFxEditTextCharacterDef {
  GFxEditTextCharacter *vfunction9(int *param_1, GFxLogConstants param_2,
                                   int param_3);
};
namespace GMemory {
void *__stdcall Alloc(unsigned int size);
}
// FUNCTION: 0x0092F870
GFxEditTextCharacter *
GFxEditTextCharacterDef::vfunction9(int *param_1, GFxLogConstants param_2,
                                    int param_3) {
  GFxEditTextCharacter *p = (GFxEditTextCharacter *)GMemory::Alloc(0xf4);
  if (p) {
    ((unsigned *)p)[1] = 0x56471e89;
    ((unsigned *)p)[2] = 0x9fe1234a;
    return new (p) GFxEditTextCharacter(this, param_3, param_1, param_2);
  }
  return 0;
}
