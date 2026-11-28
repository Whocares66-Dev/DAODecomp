#include "Pathfinding/AreaGridMap.h"

typedef std::map<int, Pathfinding::AreaGridEntry *>::_Mybase ClipTree;
template <> void ClipTree::_Erase(_Nodeptr);
template <> ClipTree::iterator ClipTree::erase(iterator first, iterator last);

template <> __declspec(noinline) ClipTree::_Nodeptr ClipTree::_Buynode()
{
    _Nodeptr node = this->_Alnod.allocate(1);
    this->_Alptr.construct(&_Left(node), 0);
    this->_Alptr.construct(&_Parent(node), 0);
    this->_Alptr.construct(&_Right(node), 0);
    _Color(node) = _Black;
    _Isnil(node) = false;
    return node;
}

template <> __declspec(noinline) void ClipTree::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
    {
        _Ptr = _Min(_Right(_Ptr));
    }
    else
    {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
            _Ptr = parent;
        _Ptr = parent;
    }
}

// FUNCTION: 0x00A48600
void Pathfinding::AreaGridMap::Clear()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// FUNCTION: 0x00A486A0
int Pathfinding::AreaGridMap::Find(int key)
{
    return (int)FindValue(key);
}

// FUNCTION: 0x00A48730
bool Pathfinding::AreaGridMap::RemoveAreaGrid(int key)
{
    if (Find(key) != 0)
    {
        FUN_00A486B0(&key);
    }
    return true;
}

// FUNCTION: 0x00A487A0
Pathfinding::AreaGridMap::AreaGridMap()
{
    defaultValue = 0;
}

// FUNCTION: 0x00A487D0
Pathfinding::AreaGridMap::~AreaGridMap()
{
    Clear();
}

// FUNCTION: 0x00A48E30
bool Pathfinding::AreaGridMap::AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void *extra)
{
    AreaGridKey out;
    if (Find(areaId) == 0)
    {
        AreaGridEntry *node = new AreaGridEntry(bounds, true, extra);
        node->unk4 = areaId;
        node->unk8 = s0;
        bounds.v1 = (unsigned int)node;
        bounds.v0 = areaId;
        FUN_00842950(&out, (int *)&bounds.v0);
    }
    return true;
}
