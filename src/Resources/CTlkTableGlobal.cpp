#include "PCH/ResourcesPCH.h"
#include "CTlkTable.h"
#include "EclipseGame.h"
#include <LocString.h>
#include <windows.h>

extern CTlkTable *g_tlkTable;

// FUNCTION: 0x005D64E0
void __fastcall CTlkTable::CreateGlobal(CClientExoApp *)
{
    g_tlkTable = new CTlkTable();
    {
        ECBase::ECString core(L"Core");
        g_tlkTable->LoadTables(core);
    }
    if (EclipseGame::Get() != 0)
    {
        Eclipse::IPlatform *obj = EclipseGame::Get()->platform;
        if (obj != 0)
        {
            LocString s(0x63788);
            if (s.EnsureResolved() != 0)
            {
                char *txt = (char *)s.GetText();
                const wchar_t *lp;
                if (*(unsigned int *)(txt + 0x18) >= 8)
                {
                    lp = *(const wchar_t **)(txt + 4);
                }
                else
                {
                    lp = (const wchar_t *)(txt + 4);
                }
                SetWindowTextW((HWND)obj->vf10(), lp);
            }
        }
    }
}
