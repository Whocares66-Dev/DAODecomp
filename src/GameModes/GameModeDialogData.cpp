#include "GameModeDialogData.h"

// From src/GameModes/0x0068CC00_GameModeDialogData_FreeContents.cpp
// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation *c = this->conversation;
    if (c != 0)
    {
        c->~Conversation();
        ::operator delete(c);
        this->conversation = 0;
    }
}

// From src/GameModes/0x0068CEE0_GameModeDialogData_Create.cpp
// FUNCTION: 0x0068CEE0
void *GameModeDialogData::Create(unsigned int ownerId, unsigned int targetId, void *name, unsigned char force)
{
    Conversation *c = new Conversation();
    if (c != 0)
    {
        if (c->Open(ownerId, targetId, name))
        {
            void *mem = ::operator new(0xc);
            if (mem != 0)
            {
                GameModeDialogData *d = (GameModeDialogData *)mem;
                d->GameModeDialogData::GameModeDialogData(c, force);
                return d;
            }
        }
    }
    return 0;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf0C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeDialogData::vf0C()
{
    return reinterpret_cast<int>(this);
}
