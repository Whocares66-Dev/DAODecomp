#include <memory>
#include "ECFileAccess/Aliases.h"

// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode* node = head; node != 0; node = head) {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}
