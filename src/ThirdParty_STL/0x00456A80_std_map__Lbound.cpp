#include <map>
#include <string>

// Keep the header's compact container declarations distinct from VC8's templates.
#define STDWSTRING_H
#define map InputModeGroupMap
#define _Tree InputModeGroupTree
#include "InputModeGroup.h"
#undef _Tree
#undef map
#undef STDWSTRING_H

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(void* object = 0);
    SynchSafePointer(const SynchSafePointer&);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
// FUNCTION: 0x00456A80 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Multithreading::SynchSafePointer<int>>>::_Lbound
typedef Multithreading::SynchSafePointer<int> Handle;
typedef std::_Tree<std::_Tmap_traits<std::wstring, Handle, std::less<std::wstring>,
    std::allocator<std::pair<const std::wstring, Handle> >, false> > HandleTree;
template HandleTree::_Nodeptr HandleTree::_Lbound(const std::wstring&) const;
