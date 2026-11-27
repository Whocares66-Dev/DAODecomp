#include "CreatureAbilities.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "ECBase/ECString.h"

using ECBase::ECString;

extern CRules* g_rules;
extern ECString g_emptyString;
extern const wchar_t DAT_00ADEE0C[];

static __forceinline C2DASource* FindTableByName(GdaStore* store, const ECString& name)
{
    return store->FindTableByName(const_cast<ECString*>(&name));
}

static inline const wchar_t& characterOrTerminator(const ECString& text, ECString::size_type index)
{
    if (index <= text.size())
        return text[index];
    return text[text.size()];
}

// FUNCTION: 0x0062A560
ECString CreatureAbilities::GetModuleOverrideListWithCurrent()
{
    C2DASource* table = FindTableByName(g_rules->gdaStore, L"ModuleOverrides");
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    ECString sp;
    if (name.EqualsNoCase("single player")) {
        sp.Assign(L"SP");
    }
    if (table != 0) {
        ECString value;
        int count = table->vf14();
        for (int i = 0; i < count; ++i) {
            table->GetStringByRowIndex(i, 0xc9112dda, &value);
            if (value.Trim(DAT_00ADEE0C).EqualsNoCase(name)) {
                table->GetStringByRowIndex(i, 0x634d845d, &sp);
            }
        }
    }
    if (sp != &g_emptyString) {
        if (moduleOverrideList != &g_emptyString) {
            if (characterOrTerminator(moduleOverrideList, moduleOverrideList.size() - 1) != L';') {
                moduleOverrideList.append(";");
            }
        }
        return moduleOverrideList + sp + ";";
    }
    return moduleOverrideList;
}
