#pragma once
#include "ECBase/ECString.h"

#include "SmartData/TokenStringReplacer.h"

#include "Map.h"

// out of line in the exe: the id map's tree operator[] (0x0051FD90;
// AddTokenObserver 0x0051A3C0, AddTokenObserverWithID 0x0051A4A0)
template <>
void *&std::map<unsigned int, void *>::operator[](const unsigned int &key);
#include <hash_map>
template <>
void *&stdext::hash_map<ECBase::ECString, void *>::operator[](
    const ECBase::ECString &key);

#include "GuiMovie.h"

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
  ScaleformTokenObserver(GuiMovie *movie, ECBase::ECString *label,
                         unsigned int id, ECBase::ECString *tokenPath,
                         ECBase::ECString *extra, float delay);
  virtual ~ScaleformTokenObserver();
  virtual void OnTokenChanged(void *value);
  void Rebind(const ECBase::ECString &label);

  GuiMovie *movie;
  ECBase::ECString label;
  ECBase::ECString other80;
  unsigned int id;
};
} // namespace GUI
