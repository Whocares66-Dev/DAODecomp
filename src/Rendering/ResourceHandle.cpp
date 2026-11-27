#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h" // verified class header (tools/adopt.py)

namespace Graphics {
class Texture;
}

// SynchSafePointer<T>::operator=: one body for every T whose virtual
// SynchSafePointerListBase sits behind the target's vbtable at +4 (the linker
// folds the instantiations); defined here for its first user,
// FBTextureResource's texture.
// FUNCTION: 0x004F4710
template <class T>
Multithreading::SynchSafePointer<T> &
Multithreading::SynchSafePointer<T>::operator=(const SynchSafePointer &other) {
  if (target != other.target) {
    if (target != 0) {
      int *vbt = *(int **)((char *)target + 4);
      Multithreading::SynchSafePointerListBase *list =
          (Multithreading::SynchSafePointerListBase *)((char *)target + 4 +
                                                       vbt[1]);
      list->Remove((unsigned int)this, weak);
    }
    target = other.target;
    weak = other.weak;
    if (target != 0) {
      int *vbt = *(int **)((char *)target + 4);
      Multithreading::SynchSafePointerListBase *list =
          (Multithreading::SynchSafePointerListBase *)((char *)target + 4 +
                                                       vbt[1]);
      list->AddHolder(this, weak);
    }
  }
  return *this;
}
template Multithreading::SynchSafePointer<Graphics::Texture> &
Multithreading::SynchSafePointer<Graphics::Texture>::operator=(
    const Multithreading::SynchSafePointer<Graphics::Texture> &);
