#include "PCH/DataPCH.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenPath.h"
#include <stddef.h>
#include <vector>

// FUNCTION: 0x005C7E80
SmartData::TokenStringReplacer::TokenStringReplacer(const ECBase::ECString *path, float period) : TokenStringObserver(path, period)
{
}

// FUNCTION: 0x005C7EF0
SmartData::TokenStringReplacer::~TokenStringReplacer()
{
}

// FUNCTION: 0x005C7F50
void SmartData::TokenStringReplacer::RefreshText()
{
    if (finalAttribute != 0 && finalAttribute != &g_nullAttribute)
    {
        finalAttribute->GetTextInto(&text44);
        OnTokenChanged(&text44);
        return;
    }
    text44.Assign(L"");
    OnTokenChanged(&text44);
}

// FUNCTION: 0x005C7FA0 SmartData::TokenStringReplacer::`scalar deleting destructor'

// FUNCTION: 0x005C7FC0
void SmartData::TokenStringReplacer::RefreshEmbeddedText(std::vector<TokenPath> *paths)
{
    text44 = TokenManager::Get()->ReplaceTokens(text, paths);
    OnTokenChanged(&text44);
}

// FUNCTION: 0x005C8050
void SmartData::TokenStringReplacer::UpdateValue()
{
    if (singlePath != 0)
    {
        RefreshText();
        return;
    }
    RefreshEmbeddedText(0);
}
