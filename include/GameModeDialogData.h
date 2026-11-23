#pragma once
#include "GameModeData.h"

class Conversation {
public:
    Conversation();
    ~Conversation();
    bool Open(unsigned int ownerId, unsigned int otherId, void* dlgName);
    char pad0[0xa0];
};



class GameModeDialogData : public GameModeData {
public:
    virtual void FreeContents();
    virtual int vf0C();
    GameModeDialogData(Conversation* c, unsigned char f) : force(f), conversation(c) {}
    static void* Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force);
    unsigned char force;
    Conversation* conversation;
};
