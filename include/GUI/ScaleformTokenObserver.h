#pragma once
#include "ECBase/ECString.h"

#include "SmartData/TokenStringReplacer.h"

#include "Map.h"

#include "ECBase/ECStringHashParams.h"
template <>
void *&stdext::hash_map<ECBase::ECString, void *, ECBase::ECHashParams<ECBase::ECString> >::operator[](
    const ECBase::ECString &key);

#include "GuiMovie.h"

namespace GUI
{
class ScaleformTokenObserver : public SmartData::TokenStringReplacer
{
  public:
    ScaleformTokenObserver(GuiMovie *movie, ECBase::ECString *label, unsigned int id, ECBase::ECString *tokenPath,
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
