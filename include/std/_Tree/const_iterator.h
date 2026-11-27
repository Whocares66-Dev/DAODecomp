#pragma once

// Use the original VC8 definitions: _Tree is a class template, and its nested
// const_iterator includes the iterator base and node pointer used by _Inc.
// The matched specialization is std::multimap<std::wstring, void*>.
// Its inherited _Mycont is a const std::_Container_base* at +0, rather than
// the packet's CCObject*. The typed _Nodeptr _Ptr follows at +4. There are
// no virtual functions. Keep the SDK hierarchy instead of duplicating it.
#include <map>
#include <string>

typedef std::multimap<std::wstring, void *>::_Mybase DAO_WStringMultimapTree;
typedef char DAO_TreeConstIteratorSize
    [sizeof(DAO_WStringMultimapTree::const_iterator) == 8 ? 1 : -1];
