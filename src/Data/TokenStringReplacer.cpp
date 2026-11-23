#define wstring VC8WString
#include "Messages/Observer.h"
#undef wstring
#include "../../include/SmartData/TokenStringReplacer.h"

namespace SmartData {
extern int g_nullAttribute;
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    std::wstring ReplaceTokens(const std::wstring& text, std::vector<TokenPath>* outTokenPaths);
};
}

#include <stddef.h>
namespace {
typedef SmartData::TokenStringReplacer StdLayoutClass0;
typedef char StdOffset0_text[offsetof(StdLayoutClass0, text) == 0x14 ? 1 : -1];
typedef char StdOffset0_resolved[offsetof(StdLayoutClass0, resolved) == 0x30 ? 1 : -1];
typedef char StdOffset0_singlePath[offsetof(StdLayoutClass0, singlePath) == 0x32 ? 1 : -1];
typedef char StdOffset0_pad33[offsetof(StdLayoutClass0, pad33) == 0x33 ? 1 : -1];
typedef char StdOffset0_finalAttribute[offsetof(StdLayoutClass0, finalAttribute) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_text44[offsetof(StdLayoutClass0, text44) == 0x44 ? 1 : -1];
}

// From src/Data/0x005C7E80_SmartData_TokenStringReplacer_TokenStringReplacer.cpp
// FUNCTION: 0x005C7E80
SmartData::TokenStringReplacer::TokenStringReplacer(void* path, float period)
    : TokenStringObserver(path, period)
{
}

// From src/Data/0x005C7EF0_SmartData_TokenStringReplacer_TokenStringReplacer.cpp
// FUNCTION: 0x005C7EF0
SmartData::TokenStringReplacer::~TokenStringReplacer()
{
}

// From src/Data/0x005C7F50_SmartData_TokenStringReplacer_RefreshText.cpp
// FUNCTION: 0x005C7F50
void SmartData::TokenStringReplacer::RefreshText()
{
    if (finalAttribute != 0 && finalAttribute != (IAttribute*)&g_nullAttribute) {
        finalAttribute->GetTextInto(&text44);
        OnTokenChanged(&text44);
        return;
    }
    text44.Assign(L"");
    OnTokenChanged(&text44);
}

// From src/Data/0x005C7FC0_SmartData_TokenStringReplacer_RefreshEmbeddedText.cpp
// FUNCTION: 0x005C7FC0
void SmartData::TokenStringReplacer::RefreshEmbeddedText(std::vector<TokenPath>* paths)
{
    reinterpret_cast<std::wstring&>(text44) = TokenManager::Get()->ReplaceTokens(text, paths);
    OnTokenChanged(&text44);
}

// From src/Data/0x005C8050_SmartData_TokenStringReplacer_UpdateValue.cpp
// FUNCTION: 0x005C8050
void SmartData::TokenStringReplacer::UpdateValue()
{
    if (singlePath != 0) {
        RefreshText();
        return;
    }
    RefreshEmbeddedText(0);
}







