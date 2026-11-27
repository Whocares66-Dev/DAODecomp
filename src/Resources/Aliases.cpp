#include "ECFileAccess/Aliases.h"
#include <memory>

extern ECBase::ECString g_emptyString;

static __forceinline bool ResolveAlias(ECFileAccess::AliasNode* node,
    const ECBase::ECString& prefix, ECBase::ECString& result)
{
    for (; node; node = node->next) {
        if (node->entry.first == prefix) {
            result = node->entry.second;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode* node = head; node != 0; node = head) {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}

// FUNCTION: 0x004CA710
bool ECFileAccess::Aliases::Remove(void* name)
{
    bool result = false;
    const ECBase::ECString& alias = *static_cast<const ECBase::ECString*>(name);
    if (alias.size() > 0) {
        AliasNode* prev = 0;
        AliasNode* node = head;
        while (node != 0) {
            if (node->entry.first == alias) {
                if (prev != 0) {
                    prev->next = node->next;
                } else {
                    head = node->next;
                }
                delete node;
                result = true;
                break;
            }
            prev = node;
            node = node->next;
        }
    }
    return result;
}

// FUNCTION: 0x004CA780
ECBase::ECString ECFileAccess::Aliases::Path(const ECBase::ECString& name)
{
    ECBase::ECString result;
    if (name.size() > 0) {
        int colon = name.find(L':', 0);
        if (colon >= 0) {
            AliasNode* node = head;
            ECBase::ECString prefix = name.CheckedSubstring(0, colon);
            if (!node || !ResolveAlias(node, prefix, result)) {
                result = prefix;
                result.append(L":");
            }
            name.CheckedSubstring(colon + 1, name.size()).ToLowerAscii(prefix);
            result.append(prefix);
        } else {
            result = name;
        }
    }
    return result;
}

// FUNCTION: 0x004CA8D0
const ECBase::ECString& ECFileAccess::Aliases::Find(const ECBase::ECString& name)
{
    if (name.size() > 0) {
        for (AliasNode* node = head; node != 0; node = node->next) {
            if (node->entry.first == name) {
                return node->entry.second;
            }
        }
    }
    return g_emptyString;
}
