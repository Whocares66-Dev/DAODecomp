#include "PCH/CorePCH.h"
#include "Map.h"

namespace Gff4
{
class Block;

} // namespace Gff4

typedef Map<unsigned int, Gff4::Block *> BlockMapStorage;

typedef BlockMapStorage::Tree::_Mybase BlockTree;

template <> BlockTree::_Nodeptr BlockTree::_Buynode();

// FUNCTION: 0x004DC000 Map<unsigned int,Gff4::Block*>::Map
template BlockMapStorage::Map(Gff4::Block *);
