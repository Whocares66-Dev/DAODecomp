#pragma once

#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/TokenPath.h"
#include "Messages/Observer.h"
#include "SmartData/TokenStringObserver.h"

namespace SmartData
{
class TokenStringReplacer : public TokenStringObserver
{
  public:
    TokenStringReplacer(const ECBase::ECString *path, float period);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(const ECBase::ECString &value)
    {
    }
    void RefreshText();
    void RefreshEmbeddedText(std::vector<TokenPath> *paths);
    ECBase::ECString text44;
};
} // namespace SmartData
