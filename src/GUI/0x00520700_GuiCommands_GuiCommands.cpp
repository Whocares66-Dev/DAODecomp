#include <windows.h>
void operator_delete(void* p);
namespace std {
struct _TreeIter { void* container; void* node; };
struct _Tree {
    int pad0; void** head; unsigned size; int pad1[2];
    _TreeIter erase(_TreeIter first, _TreeIter last);
    ~_Tree() {
        _TreeIter first = {this, *head};
        _TreeIter last = {this, head};
        erase(first, last);
        delete head;
        head = 0; size = 0;
    }
};
}
namespace Core { template<class K, class V> struct Map { std::_Tree map; }; }
class GuiCommands {
public:
    Core::Map<unsigned int, void*> fsCommands;
    Core::Map<unsigned int, void*> externalInterfaceCommands;
    ~GuiCommands();
};
// FUNCTION: 0x00520700
GuiCommands::~GuiCommands() {}

