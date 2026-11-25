#include "CCItem.h"
#include "Backpack.h"
#include "CResRef.h"
#include "Inventory.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <new>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include <ItemMove.h>


class CResRef;

class PlotItems;
class Money;



extern CRules* g_rules;
typedef SmartData::Attribute<int> IntAttr;
typedef ECBase::ECDynArray<IntAttr> RecipeArray;
// the exe calls the array's Contains out of line (0x0073FD60)
template<> bool ECBase::ECDynArray<IntAttr>::Contains(const IntAttr& value) throw();


// FUNCTION: 0x0073FE00
CCItem* Inventory::CraftRecipe(int recipe)
{
    int counts[4];
    bool missing;
    {
        IntAttr key(recipe);
        missing = !craftingRecipes.GetAddress()->Contains(key);
    }

    if (!missing) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x90);
        if (table) {
            table->GetIntByRowId(recipe, 0xf0bbe6cd, &counts[0]);
            table->GetIntByRowId(recipe, 0xdb96b50e, &counts[1]);
            table->GetIntByRowId(recipe, 0xc28d844f, &counts[2]);
            table->GetIntByRowId(recipe, 0x8dcc1288, &counts[3]);

            ECBase::ECString tags[4];
            table->GetStringByRowId(recipe, 0xaa61c415, &tags[0]);
            table->GetStringByRowId(recipe, 0x814c97d6, &tags[1]);
            table->GetStringByRowId(recipe, 0x9857a697, &tags[2]);
            table->GetStringByRowId(recipe, 0xd7163050, &tags[3]);

            ItemLocation* loc = backpack.Get();
            for (unsigned i = 0; i < 4; ++i) {
                if (counts[i] > 0 && loc->CountByTag(tags[i]) < counts[i])
                    return 0;
            }

            {
                ECBase::ECString name;
                table->GetStringByRowId(recipe, 0x781ea8e1, &name);
                CCItem* item = new CCItem(-1, 0);
                if (item) {
                    int loaded;
                    {
                        CResRef ref(name);
                        loaded = item->LoadTemplate(ref, false, 0);
                    }
                    if (!loaded) {
                        delete item;
                        return 0;
                    }

                    item->wsD = name;
                    for (unsigned j = 0; j < 4; ++j) {
                        int remaining = counts[j];
                        while (remaining > 0) {
                            CCItem* ingredient = loc->FindByTag(tags[j]);
                            if (!ingredient)
                                break;

                            if (ingredient->IsStackable()) {
                                int take = ingredient->stackSize.Get();
                                if (take >= remaining)
                                    take = remaining;
                                if (take)
                                    remaining -= take;
                                ItemMove move = loc->Remove(ingredient, take);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            } else {
                                --remaining;
                                ItemMove move = loc->Remove(ingredient, -1);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            }
                        }
                    }
                    loc->AddItemFindingPlace(item);
                    return item;
                }
            }
        }
    }
    return 0;
}
