#include "C2DASource.h"
// CRules.h carries a legacy, shorter C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource

extern CRules* g_rules;

namespace SmartData {
class IntAttribute {
public:
    int Get();
};
}

class CCItem {
public:
    int pad0[0x4FC / 4];
    SmartData::IntAttribute materialType;
    int GetMaterialTypeMaterial();
};

// FUNCTION: 0x00753C90
int CCItem::GetMaterialTypeMaterial()
{
    SmartData::IntAttribute* a = &materialType;
    int local_4 = 0;
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0x59));
    if (table != 0) {
        table->GetIntByRowId(a->Get(), 0x56bce3d9, &local_4);
    }
    return local_4;
}
