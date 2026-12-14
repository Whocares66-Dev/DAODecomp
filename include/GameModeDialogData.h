#pragma once
#include "GameModeData.h"

#include "Conversation.h"

class GameModeDialogData : public GameModeData
{
  public:
    virtual void FreeContents();
    virtual GameModeDialogData *vf0C();
    GameModeDialogData(Conversation *c, bool f) : force(f), conversation(c)
    {
    }
    static GameModeData *Create(unsigned int ownerId, unsigned int targetId, ECBase::ECString *name, bool force);
    bool force;
    Conversation *conversation;
};
