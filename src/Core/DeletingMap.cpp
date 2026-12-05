#include "PCH/CorePCH.h"
#include "DeletingMap.h"
#include "GUI/GUIScene.h"

typedef DeletingMap<int, GUI::GUIScene *> SceneMap;
typedef SceneMap::Tree::_Mybase SceneTree;

template __declspec(noinline) void SceneTree::_Erase(_Nodeptr);

// FUNCTION: 0x0062B530
template <> inline __declspec(noinline) void SceneMap::DeleteAll()
{
    const Tree &scenes = entries;
    for (Tree::const_iterator it = scenes.begin(); it != scenes.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

void dao_emit_DeletingMap_SceneMap_DeleteAll(SceneMap *p)
{
    p->DeleteAll();
}
