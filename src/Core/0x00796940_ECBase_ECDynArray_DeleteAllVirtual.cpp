// best attempt, score 0 (0 = match), terra, from a run that did not finish (no-result: rate limited: codex usage limit: The candidate now matches through the deletion loop and most of the storage cleanup. Th)
#include <vector>
// Keep the header's simplified standard-library helpers separate from MSVC STL.
#define wstring CreaturePropertyWstring
#define vector CreaturePropertyVector
#include "CreatureProperty.h"
#undef vector
#undef wstring

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:


 void DeleteAllVirtual(bool freeStorage);
};
}
// FUNCTION: 0x00796940
void ECBase::ECDynArray<CreatureProperty*>::DeleteAllVirtual(bool freeStorage)
{
 unsigned int count = this->size();
 for (unsigned int i = 0; i < count; ++i) delete (*this)[i];
 if (freeStorage) {
   this->clear();
   std::vector<CreatureProperty*>().swap(*this);
 } else this->resize(0, 0);
}



