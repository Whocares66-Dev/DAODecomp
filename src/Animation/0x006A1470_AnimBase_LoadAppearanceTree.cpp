#include "AnimBase.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"

extern CRules* g_rules;

// FUNCTION: 0x006A1470
bool __cdecl AnimBase::LoadAppearanceTree(AnimBase* animBase, int row, int arg3, unsigned int columnHash, unsigned char gender, unsigned char gender2, unsigned char isOverride)
{
    ECBase::ECString oldTree;
    ECBase::ECString newTree;
    bool hasOld = g_rules->GetString(2, row, columnHash, &oldTree);
    bool hasNew = g_rules->GetString(2, arg3, columnHash, &newTree);
    bool changed = false;

    if (hasOld && gender2 == 2 && oldTree.size() != 0) {
        unsigned int idx = oldTree.find(L'.', 0);
        if (idx != 0xffffffff) {
            ECBase::ECString femTree = oldTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree)) {
                oldTree = femTree;
            }
        }
    }
    if (hasNew && gender == 2 && newTree.size() != 0) {
        unsigned int idx = newTree.find(L'.', 0);
        if (idx != 0xffffffff) {
            ECBase::ECString femTree = newTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree)) {
                newTree = femTree;
            }
        }
    }
    bool diff = oldTree != &newTree;
    int position = 0;
    if (hasOld && (!hasNew || diff)) {
        position = animBase->FindTreeIndex(oldTree);
        animBase->RemoveTree(&oldTree, 0xf);
        changed = true;
    }
    if (hasNew) {
        unsigned int flags = 0x0f;
        if (isOverride != 0) {
            flags = 0x1f;
        }
        animBase->AddTree(newTree, flags);
        if (changed) {
            animBase->SetBlendTreePriority(&newTree, position);
        }
        changed = true;
    }
    return changed;
}
