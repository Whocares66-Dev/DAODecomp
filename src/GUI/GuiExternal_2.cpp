#include <windows.h>
#include "GuiExternal.h"
#include "ECBase/ECString.h"
#include "GuiMovie.h"
#include "Messages/GFxValueDataStream.h"
#include "Messages/Message.h"
#include "SmartData/IAttribute.h"
#include "SmartData/TokenManager.h"
#include "gfx/GFxPlayer.h"

// From src/GUI/0x0051CD50_GuiExternal_AddTokenObserver.cpp
// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie *movie, const GFxValue *args)
{
    const char *lb = args[0].GetString();
    ECBase::ECString label(lb);
    const char *ex = args[1].GetString();
    ECBase::ECString extra(ex);
    const char *tp = args[2].GetString();
    ECBase::ECString tokenPath(tp);
    unsigned int r = movie->AddTokenObserver(&label, &tokenPath, &extra);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue((double)r));
}

// From src/GUI/0x00524E30_GuiExternal_BuildSendMessage.cpp
// FUNCTION: 0x00524E30
GuiExternal::SendMessageResult GuiExternal::BuildSendMessage(const GFxValue *args, unsigned int count)
{
    SendMessageResult result;
    result.receiver = 0;
    result.message = 0;
    if (args != 0 && count > 0)
    {
        const char *name = args[0].GetString();
        ECBase::ECString whole(name);
        unsigned int dot = (unsigned int)whole.find_last_of(L".", 0xffffffff);
        ECBase::ECString head = whole.CheckedSubstring(0, dot);
        ECBase::ECString tail = whole.CheckedSubstring(dot + 1, 0xffffffff);
        SmartData::IAttribute *t = SmartData::TokenManager::Get()->Find(head, 0);
        if (t)
        {
            Messages::MessageReceiver *r = (Messages::MessageReceiver *)t->GetOwner();
            if (r)
            {
                Messages::Message *p = Messages::FromGFxValues(tail, (void *)(args + 1), count - 1);
                if (p)
                {
                    result.receiver = r;
                    result.message = p;
                    return result;
                }
            }
        }
    }
    result.receiver = 0;
    result.message = 0;
    return result;
}
