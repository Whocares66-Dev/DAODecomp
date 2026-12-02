#include <windows.h>
#include "GuiExternal.h"
#include "ECBase/ECString.h"
#include "GuiMovie.h"
#include "Messages/GFxValueDataStream.h"
#include "SmartData/IAttribute.h"
#include "SmartData/TokenManager.h"
#include "gfx/GFxPlayer.h"

// From src/GUI/0x0051CD50_GuiExternal_AddTokenObserver.cpp
// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie *movie, const GFxValue *args)
{
    ECBase::ECString label(args[0].GetString());
    ECBase::ECString extra(args[1].GetString());
    ECBase::ECString tokenPath(args[2].GetString());
    unsigned int id = movie->AddTokenObserver(&label, &tokenPath, &extra);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue((double)id));
}

// From src/GUI/0x00524E30_GuiExternal_BuildSendMessage.cpp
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
