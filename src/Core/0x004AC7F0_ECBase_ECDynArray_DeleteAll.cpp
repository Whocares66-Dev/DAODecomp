// best attempt, score 0 (0 = match), terra, from a run that did not finish (no-result: rate limited: codex usage limit: The candidate now matches through the deletion loop and most of the storage cleanup. Th)
#include <vector>
class unk_ptr { public: virtual void unk0(); virtual void unk1(); virtual void unk2(); virtual void unk3(); virtual ~unk_ptr(); };
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:


 void DeleteAll(bool freeStorage);
};
}
// FUNCTION: 0x004AC7F0
void ECBase::ECDynArray<unk_ptr*>::DeleteAll(bool freeStorage)
{
 unsigned int count = this->size();
 for (unsigned int i = 0; i < count; ++i) delete (*this)[i];
 if (freeStorage) {
   this->clear();
   std::vector<unk_ptr*>().swap(*this);
 } else this->resize(0, 0);
}




