// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x00958090
void GFxMovieRoot::AddStickyVariable(const GASString& fullPath, const GASValue &val, SetVarType setType)
{
    GASStringContext sc(pGlobalContext, 8);
    GASString path(sc.GetBuiltin(GASBuiltin_empty_));
    GASString var(sc.GetBuiltin(GASBuiltin_empty_));
    if (!GASEnvironment::ParsePath(&sc, fullPath, &path, &var))
    {
        if (var.IsEmpty())
            return;
        path = sc.GetBuiltin(GASBuiltin__level0);
    }
    else
    {
        bool isLevel = false;
        if (path.GetSize() >= 5)
        {
            if (memcmp(path.ToCStr(), "_root", 5) == 0)
            {
                path = sc.GetBuiltin(GASBuiltin__level0) + path.Substring(5, path.GetLength());
            }
            if (memcmp(path.ToCStr(), "_level", 6) == 0)
                isLevel = true;
        }
        if (!isLevel)
            path = sc.GetBuiltin(GASBuiltin__level0dot_) + path;
    }

    StickyVarNode* pnode = 0;
    StickyVarNode* phead = 0;
    if (StickyVariables.get(path, &phead) && phead)
    {
        pnode = phead;
        while (pnode)
        {
            if (pnode->Name == var)
            {
                pnode->Value = val;
                if (!pnode->Permanent)
                    pnode->Permanent = (setType == SV_Permanent);
                return;
            }
            pnode = pnode->pNext;
        }
        pnode = new StickyVarNode(var, val, setType == SV_Permanent);
        if (pnode)
        {
            pnode->pNext = phead->pNext;
            phead->pNext = pnode;
        }
    }
    else
    {
        pnode = new StickyVarNode(var, val, setType == SV_Permanent);
        if (pnode)
            StickyVariables.set(path, pnode);
    }
}
