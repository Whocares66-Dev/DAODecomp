#pragma once

class Conversation {
public:
    Conversation();
    ~Conversation();
    bool Open(unsigned int ownerId, unsigned int otherId, void* dlgName);
    char pad0[0xa0];
};

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GameModeDialogData : public GameModeData {
public:
    virtual void FreeContents();
    virtual void vf0C();
    GameModeDialogData(Conversation* c, unsigned char f) : force(f), conversation(c) {}
    static void* Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force);
    unsigned char force;
    Conversation* conversation;
};
