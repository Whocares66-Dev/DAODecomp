// The original translation unit of the object 0x0064CA30..0x0064CA70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameModePregame.h"
#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "ECResMan/ResMan.h"
#include "GameModePregameData.h"
#include "Graphics/IMoviePlayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "InputModes.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MusicController.h"
#include "PopupData.h"
#include "RefreshCreditEntriesMessage.h"
#include "Resources.h"
#include "SaveLoadProxy.h"
#include "ShowCreditsMessage.h"
#include "SmartData/TokenManager.h"
#include "SoundManager.h"
#include "IGUISystem.h"
#include "GUI/GUICredits.h"

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

typedef SmartData::Attribute<ECBase::ECString> CreditEntry;

typedef ECBase::ECDynArray<CreditEntry> CreditEntries;

template <> std::vector<AddInRecord>::~vector();

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

static __forceinline void SetMenuTheme(const ECBase::ECString &name)
{
    MusicController *music = SoundManager::Get()->music;
    music->SetTheme(const_cast<ECBase::ECString &>(name), false);
}

static __forceinline AddInRecord &GetCreditRecord(std::vector<AddInRecord> &records, unsigned int index)
{
    return index < records.size() ? records[index] : ECBase::ECDynArray<AddInRecord>::s_default;
}

static __forceinline void AppendCredit(CreditEntries *entries, const ECBase::ECString &text)
{
    entries->push_back(text);
}

static __forceinline void AppendCreditsFile(ECBase::ECDynArray<ECBase::ECString> *files, const ECBase::ECString &name)
{
    files->push_back(GameModePregame::MakeCreditsFileName(name));
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage,
                                                        &GameModePregame::HandleMessage>
    ShowCreditsHandler;

template <> inline ShowCreditsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePregame::HandleMessage_ShowCreditsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage,
                                                        &GameModePregame::HandleMessage>
    RefreshCreditsHandler;

template <> inline RefreshCreditsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePregame::HandleMessage_RefreshCreditEntriesMessage);
}

// FUNCTION: 0x0064CA30
bool GameModePregame::AcceptData(void *data)
{
    GameModeData *source = static_cast<GameModeData *>(data);
    GameModePregameData *request = reinterpret_cast<GameModePregameData *>(source->vf18());
    if (request == 0)
    {
        source->FreeContents();
        return false;
    }
    popup = request->popup;
    initialSceneId = request->initialSceneId;
    return true;
}
