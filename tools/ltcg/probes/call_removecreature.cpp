// LTCG probe caller: two calls, as the exe has several callers (aligned root).
#include "CCArea.h"
double volatile g_ltcgD;
CCArea* volatile g_ltcgArea;
void* volatile g_ltcgCreature;
extern "C" void __cdecl ltcg_entry(void)
{
    volatile double keep = g_ltcgD;
    // the caller keeps `this` in ecx across the calls, as the exe's callers do
    CCArea* area = g_ltcgArea;
    area->RemoveFromCreatureTree(g_ltcgCreature);
    area->RemoveFromCreatureTree(g_ltcgCreature);
    g_ltcgD = keep;
}
// In the exe neither the member nor the tree's static function has a custom convention: their addresses escape here.
#include "KDCreatureTree.h"
typedef void (CCArea::*RemoveFn)(void*);
RemoveFn volatile g_ltcgEscapeRemove = &CCArea::RemoveFromCreatureTree;
typedef void (__stdcall *TreeRemoveFn)(IKDNode*, void*);
TreeRemoveFn volatile g_ltcgEscapeTree = &KDCreatureTree::RemoveCreature;
