#include "SmartData/TokenManager.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <vector>

// FUNCTION: 0x005C6C80
SmartData::IAttribute* SmartData::TokenManager::ResolvePath(const TokenPath& path, std::vector<IAttribute*>* trail)
{
    void* (IAttribute::*find)(unsigned int) = &IAttribute::FindMember;
    IAttribute* current = 0;
    if ((int)path.count > 0) {
        for (unsigned int i = 0; i < lookups.InlineSize(); ++i) {
            unsigned int key = path.segs[9][0];
            current = (IAttribute*)(lookups[i]->*find)(key);
            if (current && current != &g_nullAttribute)
                break;
        }
        if (current && current != &g_nullAttribute) {
            for (int i = 1; i < (int)path.count; ++i) {
                if (!current || current == &g_nullAttribute)
                    break;
                if (trail)
                    trail->push_back(current);
                typedef bool (__thiscall *Vf20Fn)(IAttribute*);
                if (((Vf20Fn)(*(void***)current)[8])(current)) {
                    const int* keys = &path.unk1C[18];
                    unsigned int key = keys[i];
                    current = (IAttribute*)(current->*find)(key);
                } else {
                    current = (IAttribute*)(current->*find)(current->GetMemberId(&const_cast<TokenPath&>(path).GetSegment(i)));
                }
            }
        } else {
            SetPlaceholderObject(path.segs[9][0]);
            unsigned int rootKey = path.segs[9][0];
            IAttribute* root = (IAttribute*)FindRoot(rootKey);
            if (trail)
                trail->push_back(root);
        }
        if (trail) {
            trail->push_back(current);
        }
    }
    return current;
}
