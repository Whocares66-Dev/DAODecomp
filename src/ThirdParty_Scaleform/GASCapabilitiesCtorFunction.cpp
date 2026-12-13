// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCapabilities.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxIMEManager.h"

// The platform strings System.capabilities reports on Windows.
inline GASString GFxCapabilities_Manufacturer(GASStringContext *psc)
{
    return GASString(psc->CreateConstString("Scaleform Windows"));
}

inline GASString GFxCapabilities_OS(GASStringContext *psc)
{
    return GASString(psc->CreateConstString("Windows"));
}

inline GASString GFxCapabilities_Version(GASStringContext *psc)
{
    return GASString(psc->CreateConstString("WIN 8,0,0,0"));
}

// FUNCTION: 0x009C9720
GASCapabilitiesCtorFunction::GASCapabilitiesCtorFunction(GASStringContext *psc)
{
    GASPropFlags readOnly = GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete;

    // Features the player does not have all report false.
    GASValue unsupported(false);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("avHardwareDisable")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasAccessibility")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasAudio")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasAudioEncoder")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasEmbeddedVideo")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasIME")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasMP3")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasPrinting")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasScreenBroadcast")), unsupported,
                                    readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasScreenPlayback")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasStreamingAudio")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasStreamingVideo")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("hasVideoEncoder")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("isDebugger")), unsupported, readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("localFileReadDisable")), unsupported,
                                    readOnly);

    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("language")),
                                    GASString(psc->CreateConstString("en")), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("manufacturer")),
                                    GFxCapabilities_Manufacturer(psc), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("os")), GFxCapabilities_OS(psc), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("pixelAspectRatio")), GASValue(1), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("playerType")),
                                    GASString(psc->CreateConstString("External")), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("screenColor")),
                                    GASString(psc->CreateConstString("color")), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("screenDPI")), GASValue(72), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("version")), GFxCapabilities_Version(psc),
                                    readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("windowlessDisable")), unsupported, readOnly);

    // Resolved when read (GetMember).
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("screenResolutionX")),
                                    GASValue(GASValue::UNSET), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("screenResolutionY")),
                                    GASValue(GASValue::UNSET), readOnly);
    GASFunctionObject::SetMemberRaw(psc, GASString(psc->CreateConstString("serverString")), GASValue(GASValue::UNSET),
                                    readOnly);
}

// Builds System.capabilities.serverString: every capability as a URL-encoded key=value pair.
// FUNCTION: 0x009CA210
GASString GFxCapabilities_ServerString(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    GFxString query;
    query += "A=f";
    query += "&SA=f";
    query += "&SV=f";
    query += "&EV=f";
    query += "&IME=";
    if (penv->GetMovieRoot()->GetIMEManager())
        query += "t";
    else
        query += "f";
    query += "&MP3=f";
    query += "&AE=f";
    query += "&VE=f";
    query += "&ACC=f";
    query += "&PR=f";
    query += "&SP=f";
    query += "&SB=f";
    query += "&DEB=f";

    query += "&V=";
    GFxString escaped;
    GFxString version(GFxCapabilities_Version(psc).ToCStr());
    GASGlobalContext::Escape(version.ToCStr(), version.GetSize(), &escaped);
    query += escaped.ToCStr();

    query += "&M=";
    escaped.Clear();
    GFxString maker(GFxCapabilities_Manufacturer(psc).ToCStr());
    GASGlobalContext::Escape(maker.ToCStr(), maker.GetSize(), &escaped);
    query += escaped.ToCStr();

    GViewport view;
    penv->GetMovieRoot()->GetViewport(&view);
    query += "&R=";
    query += GASValue(view.BufferWidth).ToString(penv).ToCStr();
    query += "x";
    query += GASValue(view.BufferHeight).ToString(penv).ToCStr();

    query += "&DP=72";
    query += "&COL=color";
    query += "&AR=1.0";

    query += "&OS=";
    escaped.Clear();
    GFxString os(GFxCapabilities_OS(psc).ToCStr());
    GASGlobalContext::Escape(os.ToCStr(), os.GetSize(), &escaped);
    query += escaped.ToCStr();

    query += "&L=en";
    query += "&PT=External";
    query += "&AVD=f";
    query += "&LFD=f";
    query += "&WD=f";
    return penv->CreateString(query);
}

// FUNCTION: 0x009CA6F0
bool GASCapabilitiesCtorFunction::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (penv->IsCaseSensitive())
    {
        if (name == "screenResolutionX")
        {
            GViewport vp;
            penv->GetMovieRoot()->GetViewport(&vp);
            *val = GASValue(vp.BufferWidth);
            return true;
        }
        else if (name == "screenResolutionY")
        {
            GViewport vp;
            penv->GetMovieRoot()->GetViewport(&vp);
            *val = GASValue(vp.BufferHeight);
            return true;
        }
        else if (name == "hasIME")
        {
            GFxIMEManager *pimeManager = penv->GetMovieRoot()->GetIMEManager();
            *val = GASValue(pimeManager != 0);
            return true;
        }
        else if (name == "serverString")
        {
            *val = GASValue(GFxCapabilities_ServerString(penv));
            return true;
        }
    }
    else
    {
        GASStringContext *psc = penv->GetSC();
        if (psc->CompareConstString_CaseInsensitive(name, "screenResolutionX"))
        {
            GViewport vp;
            penv->GetMovieRoot()->GetViewport(&vp);
            *val = GASValue(vp.BufferWidth);
            return true;
        }
        else if (psc->CompareConstString_CaseInsensitive(name, "screenResolutionY"))
        {
            GViewport vp;
            penv->GetMovieRoot()->GetViewport(&vp);
            *val = GASValue(vp.BufferHeight);
            return true;
        }
        else if (psc->CompareConstString_CaseInsensitive(name, "hasIME"))
        {
            GFxIMEManager *pimeManager = penv->GetMovieRoot()->GetIMEManager();
            *val = GASValue(pimeManager != 0);
            return true;
        }
        else if (psc->CompareConstString_CaseInsensitive(name, "serverString"))
        {
            *val = GASValue(GFxCapabilities_ServerString(penv));
            return true;
        }
    }
    return GASFunctionObject::GetMember(penv, name, val);
}

// FUNCTION: 0x009CA9B0
GASFunctionRef GASCapabilitiesCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASCapabilitiesCtorFunction(&sc));
    GPtr<GASObject> proto(new GASObjectProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor), GPtr<GASObject>::Adopt);
    pgc->SetPrototype(GASBuiltin_Capabilities, proto);
    pgc->SystemPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_Capabilities), GASValue(ctor));
    return ctor;
}
