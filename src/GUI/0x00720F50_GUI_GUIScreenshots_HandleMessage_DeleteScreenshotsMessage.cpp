#include "GUI/GUIScreenshots.h"
#include "ECFileAccess/Aliases.h"

#ifdef DeleteFile
#undef DeleteFile
#endif

namespace ECFileAccess {
bool __cdecl DeleteFile(const ECBase::ECString& path);  // 0x004C8F60
}

// FUNCTION: 0x00720F50
bool GUI::GUIScreenshots::HandleMessage_DeleteScreenshotsMessage(const ::DeleteScreenshotsMessage& message)
{
    SaveChangedDescriptions();
    typedef ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > StrAttrArray;
    typedef ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > BoolAttrArray;

    unsigned int i = 0;
    StrAttrArray* files = listA.GetValueAddress();
    for (; i < files->InlineSize(); ++i) {
        BoolAttrArray* selected = listC.GetValueAddress();
        if ((*selected)[i].Get() == 1) {
            ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"SCREENSHOTS")) + *(*files)[i].GetValueAddress();
            ECFileAccess::DeleteFile(path);
        }
    }
    RefreshData();
    return true;
}
