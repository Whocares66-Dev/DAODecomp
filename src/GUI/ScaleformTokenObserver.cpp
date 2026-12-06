// The original translation unit of the object 0x00524A80..0x00524E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include <vector>
#include "GUI/ScaleformTokenObserver.h"
#include <stddef.h>

namespace
{
typedef GUI::ScaleformTokenObserver StdLayoutClass0;

typedef char StdOffset0_movie[offsetof(StdLayoutClass0, movie) == 0x60 ? 1 : -1];

typedef char StdOffset0_label[offsetof(StdLayoutClass0, label) == 0x64 ? 1 : -1];

typedef char StdOffset0_other80[offsetof(StdLayoutClass0, other80) == 0x80 ? 1 : -1];

typedef char StdOffset0_id[offsetof(StdLayoutClass0, id) == 0x9C ? 1 : -1];

} // namespace

#include "Messages/GFxValueDataStream.h"
#include "GuiExternal.h"
#include "gfx/GFxPlayer.h"
#include "ECBase/ECString.h"
#include "MessageRegistry.h"
#include <istream>
#include "IdMap.h"
#include "Messages/InputStringDataStream.h"
#include "Messages/Message.h"
#include "Messages/MessageFactoryRegistry.h"
#include "StringMap.h"
#include "Messages/PostedMessage.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IAttribute.h"
#include <deque>

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);

template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// Stray COMDAT annotation (owned by earlier TU in exe):
// FUNCTION: 0x00474FD0 Messages::MessageFactoryEntry::~MessageFactoryEntry

// From src/GUI/0x00524A80_GUI_ScaleformTokenObserver_ScaleformTokenObserver.cpp
// FUNCTION: 0x00524A80
GUI::ScaleformTokenObserver::ScaleformTokenObserver(GuiMovie *movieArg, ECBase::ECString *labelArg, unsigned int idArg,
                                                    ECBase::ECString *tokenPath, ECBase::ECString *extra, float delay)
    : SmartData::TokenStringReplacer(tokenPath, delay), movie(movieArg), label(*extra), other80(*labelArg), id(idArg)
{
}

// From src/GUI/0x00524B10_GUI_ScaleformTokenObserver_ScaleformTokenObserver.cpp
// FUNCTION: 0x00524B10
GUI::ScaleformTokenObserver::~ScaleformTokenObserver()
{
}

// From src/GUI/0x00524B80_GUI_ScaleformTokenObserver_Rebind.cpp
// FUNCTION: 0x00524B80
void GUI::ScaleformTokenObserver::Rebind(const ECBase::ECString &label)
{
    SmartData::TokenStringObserver::Refresh();
    this->label = label;
}

// From src/GUI/0x00524BA0_GUI_ScaleformTokenObserver_OnTokenChanged.cpp
// FUNCTION: 0x00524BA0
void GUI::ScaleformTokenObserver::OnTokenChanged(void *value)
{
    GuiMovie *m = this->movie;
    if (m != 0)
    {
        m->QueueTokenValue(this->id, (ECBase::ECString *)value);
    }
}

// From src/Messaging/0x00524BE0_Messages_FromCallbackText.cpp

namespace Messages
{
// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
PostedMessage FromCallbackText(const ECBase::ECString &text);

} // namespace Messages

// FUNCTION: 0x00524BE0
Messages::PostedMessage Messages::FromCallbackText(const ECBase::ECString &text)
{
    ECBase::ECString head = text.CheckedSubstring(0, text.find_first_of(L" ", 0));
    unsigned int dot = head.find_last_of(L".", 0xffffffff);
    ECBase::ECString name = head.CheckedSubstring(0, dot);
    ECBase::ECString rest = text.CheckedSubstring(dot + 1, 0xffffffff);
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token)
    {
        void *receiver = token->GetOwner();
        if (receiver)
        {
            Message *message = FromText(rest);
            if (message)
                return PostedMessage(static_cast<MessageReceiver *>(receiver), message);
        }
    }
    return PostedMessage(0, 0);
}

namespace Messages
{
// FUNCTION: 0x00524D40
Message *FromGFxValues(const ECBase::ECString &name, void *values, unsigned int count)
{
    GFxValueDataStream stream;
    stream.SetValues(values, count);
    ECBase::ECString fullName = EnsureMessageSuffix(name);
    MessageFactoryRegistry *factory = MessageFactoryRegistry::Get();
    const wchar_t *text = fullName.c_str();
    unsigned int hash = Crc32Wide(text, fullName.size());
    Message *message = factory->CreateByHash(hash);
    if (message != 0)
        message->Read(&stream);
    return message;
}
} // namespace Messages

// FUNCTION: 0x00524E30
GuiExternal::SendMessageResult GuiExternal::BuildSendMessage(const GFxValue *args, unsigned int count)
{
    if (args != 0 && count > 0)
    {
        ECBase::ECString whole(args->GetString());
        unsigned int dot = (unsigned int)whole.find_last_of(L".", 0xffffffff);
        ECBase::ECString head = whole.CheckedSubstring(0, dot);
        ECBase::ECString tail = whole.CheckedSubstring(dot + 1, 0xffffffff);
        SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(head, 0);
        if (token != 0)
        {
            Messages::MessageReceiver *receiver = (Messages::MessageReceiver *)token->GetOwner();
            if (receiver != 0)
            {
                Messages::Message *message = Messages::FromGFxValues(tail, (void *)(args + 1), count - 1);
                if (message != 0)
                {
                    return SendMessageResult(receiver, message);
                }
            }
        }
    }
    return SendMessageResult(0, 0);
}
