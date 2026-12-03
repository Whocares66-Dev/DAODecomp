// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include <math.h>

extern const char *g_gfxBlendModeNames[15];

// Retrieves a standard ActionScript character property, including paths and
// local mouse coordinates.
// From src/ThirdParty_Scaleform/0x0097D1E0_FUN_0097D1E0.cpp
// FUNCTION: 0x0097D1E0
bool GFxASCharacter::GetStandardMember(StandardMember member, GASValue *val, bool opcodeFlag) const
{
    if (opcodeFlag && (member < M_x || member > M_ymouse))
    {
        GetASEnvironment()->LogScriptError("Invalid GetProperty query, property number %d\n", member);
        return false;
    }
    if (member == M_InvalidMember || member > M_useHandCursor || !(GetStandardMemberBitMask() & (1u << member)))
        return false;

    switch (member)
    {
    case M_x: {
        GeomDataType geomData;
        val->SetNumber(TwipsToPixels(Double(GetGeomData(geomData).X)));
        return true;
    }
    case M_y: {
        GeomDataType geomData;
        val->SetNumber(TwipsToPixels(Double(GetGeomData(geomData).Y)));
        return true;
    }
    case M_xscale: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).XScale);
        return true;
    }
    case M_yscale: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).YScale);
        return true;
    }
    case M_width: {
        GRectF bounds = GetBounds(Matrix_1);
        val->SetNumber(TwipsToPixels(floor(Double(Float(bounds.Right - bounds.Left)))));
        return true;
    }
    case M_height: {
        GRectF bounds = GetBounds(Matrix_1);
        val->SetNumber(TwipsToPixels(floor(Double(Float(bounds.Bottom - bounds.Top)))));
        return true;
    }
    case M_rotation: {
        GeomDataType geomData;
        val->SetNumber(GetGeomData(geomData).Rotation);
        return true;
    }
    case M_alpha:
        val->SetNumber(ColorTransform.M_[3][0] * 100.0);
        return true;
    case M_visible:
        val->SetBool(GetVisible());
        return true;
    case M_blendMode:
        val->SetString(GetASEnvironment()->CreateString(g_gfxBlendModeNames[GetBlendMode()]));
        return true;
    case M_name:
        val->SetString(GetName());
        return true;
    case M_enabled:
        val->SetBool(GetEnabled());
        return true;
    case M_trackAsMenu:
        val->SetBool(GetTrackAsMenu());
        return true;
    case M_target: {
        GFxString path;
        GPtr<GFxASCharacter> root = GetASRootMovie();
        const GFxASCharacter *p = this;
        do
        {
            if (p == root)
                break;
            path.Insert(p->GetName().ToCStr(), 0);
            path.Insert("/", 0);
            p = p->pParent;
        } while (p);
        val->SetString(GetASEnvironment()->CreateString(path));
        return true;
    }
    case M_parent:
        if (pParent)
        {
            val->SetAsCharacter(pParent);
        }
        else
        {
            val->SetUndefined();
        }
        return true;
    case M_droptarget: {
        val->SetUndefined();
        GFxMovieRoot *movie = GetASEnvironment()->GetMovieRoot();
        GPointF mousePos = movie->GetMouseState(0)->GetLastPosition();
        GFxASCharacter *p = movie->GetTopMostEntity(mousePos, true, this);
        GFxString path;
        GPtr<GFxASCharacter> root = GetASRootMovie();
        for (; p && p != root; p = p->pParent)
        {
            path.Insert(p->GetName().ToCStr(), 0);
            path.Insert("/", 0);
        }
        val->SetString(GetASEnvironment()->CreateString(path));
        return true;
    }
    case M_url: {
        GFxString urlStr(GetResourceMovieDef()->GetFileURL());
        GFxString escaped;
        for (UPInt i = 0, n = urlStr.GetSize(); i < n; ++i)
        {
            if (urlStr[i] == '\\')
                urlStr[i] = '/';
        }
        GASGlobalContext::EscapePath(urlStr.ToCStr(), urlStr.GetSize(), &escaped);
        val->SetString(GetASEnvironment()->CreateString(escaped));
        return true;
    }
    case M_highquality:
        val->SetBool(true);
        return true;
    case M_quality:
        val->SetString(GetASEnvironment()->CreateString("HIGH"));
        return true;
    case M_focusrect:
        if (IsFocusRectFlagDefined())
            val->SetBool(IsFocusRectFlagTrue());
        else
            val->SetNull();
        return true;
    case M_soundbuftime:
        val->SetNumber(0.0);
        return true;
    case M_xmouse: {
        GPointF mousePos = GetMovieRoot()->GetMouseState(0)->GetLastPosition();
        GPointF localPos;
        Matrix m = GetWorldMatrix();
        m.TransformByInverse(&localPos, mousePos);
        val->SetNumber(TwipsToPixels(floor(Double(localPos.x) + 0.5)));
        return true;
    }
    case M_ymouse: {
        GPointF mousePos = GetMovieRoot()->GetMouseState(0)->GetLastPosition();
        GPointF localPos;
        Matrix m = GetWorldMatrix();
        m.TransformByInverse(&localPos, mousePos);
        val->SetNumber(TwipsToPixels(floor(Double(localPos.y) + 0.5)));
        return true;
    }
    case M_tabEnabled:
        if (IsTabEnabledFlagDefined())
            val->SetBool(IsTabEnabledFlagTrue());
        else
            val->SetUndefined();
        return true;
    case M_tabIndex:
        val->SetNumber(TabIndex);
        return true;
    case M_useHandCursor:
        if (IsUseHandCursorFlagDefined())
            val->SetBool(IsUseHandCursorFlagTrue());
        else
            return false;
        return true;
    default:
        return false;
    }
}
