// The original translation unit of the object 0x00484A70..0x00485C80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECFileAccess/ImageTextInfo.h"
#include "Online/HttpRequest.h"
#include "XMLParser2/XMLAttributes.h"
#include <windows.h>
#include "OnlineFeatures.h"
#include "AddInsManager.h"
#include "AddInRecord.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "ContentManager.h"
#include "DADM.h"
#include "EclipseGame.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "HttpManager.h"
#include "LockerManager.h"
#include "ModuleResourceManager.h"
#include "OfferManager.h"
#include "LocString.h"

extern ECBase::ECString g_emptyString;

namespace Online
{
class XMLAttributesPair
{
  public:
    int pad0[2];
    XMLParser2::XMLAttributes first;
    XMLParser2::XMLAttributes second;
    ~XMLAttributesPair();
};

} // namespace Online

// From
// src/Resources/0x00484A70_ECFileAccess_ImageTextInfo_ImageTextInfo_constECFileAccess_ImageTextInfo.cpp
// FUNCTION: 0x00484A70
ECFileAccess::ImageTextInfo::ImageTextInfo(const ImageTextInfo &other) : WStringMap<ECBase::ECString>(other)
{
}

// FUNCTION: 0x00484AE0
Online::XMLAttributesPair::~XMLAttributesPair()
{
}

// From src/Online/0x004896D0_OnlineFeatures_Update.cpp

void FUN_0042EBD0();

extern CClientExoApp *g_clientExoApp;

extern CClientOptions *g_ClientOptions;

// The getter (0x00478290, one folded body) is out of line; defined after Update,
// so Update calls it with the standard convention but knows it only reads.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return value;
}

// From src/Resources/0x00484B40_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484B40
ECFileAccess::ImageTextInfo::ImageTextInfo(ECBase::ECString value)
{
    defaultValue = value;
}

// From src/Resources/0x00484BF0_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484BF0
ECFileAccess::ImageTextInfo::~ImageTextInfo()
{
}
