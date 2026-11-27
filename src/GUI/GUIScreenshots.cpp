#include "GUI/GUIScreenshots.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "DeleteScreenshotsMessage.h"
#include "UploadScreenshotsMessage.h"

extern unsigned int DAT_00AF0448;

extern unsigned int DAT_00AF0458;

inline ECFileAccess::PNGFileAccess::~PNGFileAccess() {}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name) {
    return *static_cast<const ECBase::ECString*>(ECFileAccess::Aliases::Get()->Find(&name));
}

#ifdef DeleteFile
#undef DeleteFile
#endif

namespace ECFileAccess {
bool __cdecl DeleteFile(const ECBase::ECString& path);
}


inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, SelectNoneAllScreenshotsMessage,
    &GUI::GUIScreenshots::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::SelectNoneAllScreenshotsMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage;
}

typedef ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > StringArray;

typedef ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > BoolArray;

// FUNCTION: 0x00720CD0
void GUI::GUIScreenshots::SaveChangedDescriptions() {
    ECBase::ECString basePath(FindAlias(L"SCREENSHOTS"));
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StringAttr;
    ECBase::ECDynArray<StringAttr>* fileList = listA.GetValueAddress();
    for (unsigned int i = 0; i < fileList->InlineSize(); ++i) {
        if (listE.GetValueAddress()->operator[](i).Get() == true) {
            ECFileAccess::PNGFileAccess png(
                &(basePath + *(*fileList)[i].GetValueAddress()),
                reinterpret_cast<void*>(DAT_00AF0448),
                reinterpret_cast<void*>(DAT_00AF0458),
                reinterpret_cast<void*>(2));
            if (png.handle != reinterpret_cast<void*>(-1) && png.descriptionWritten == 1) {
                png.WriteTextChunk(L"Description", *(*listB.GetValueAddress())[i].GetValueAddress());
            }
        }
    }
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

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    Handler* h = new Handler;
    if ((SelectNoneAllScreenshotsMessage::GetType::s_guard & 1) == 0) {
        SelectNoneAllScreenshotsMessage::GetType::s_guard |= 1;
        SelectNoneAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SelectNoneAllScreenshotsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007223C0
GUI::GUIScreenshots::GUIScreenshots()
    : GUIScene(L"GUIScreenshots", L"GUIScreenshots", 5, 0, 0x22)
    , listA(StringArray(0))
    , listB(StringArray(0))
    , listC(BoolArray(0))
    , listD(BoolArray(0))
    , listE(BoolArray(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIScreenshots", this);
    AddNamedMember(L"Screenshots", &listA);
    AddNamedMember(L"Selected", &listC);
    AddNamedMember(L"Descriptions", &listB);
    AddNamedMember(L"Online", &listD);
    AddNamedMember(L"DescriptionChanged", &listE);
    MessageFactoryRegistry::Get()->RegisterText<DeleteScreenshotsMessage>(L"DeleteScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<UploadScreenshotsMessage>(L"UploadScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectNoneAllScreenshotsMessage>(L"SelectNoneAllScreenshotsMessage");
    flag14C = true;
}
