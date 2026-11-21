#include "../../include/GameModeDialogData.h"

struct ECMemory {
    static void operator_delete(void* p);
};

void* operator_new(unsigned int size);

// From src/GameModes/0x0068CC00_GameModeDialogData_FreeContents.cpp
// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation* c = this->conversation;
    if (c != 0) {
        c->~Conversation();
        ECMemory::operator_delete(c);
        this->conversation = 0;
    }
}

// From src/GameModes/0x0068CEE0_GameModeDialogData_Create.cpp
// FUNCTION: 0x0068CEE0
void* GameModeDialogData::Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force)
{
    Conversation* c = new Conversation();
    if (c != 0) {
        if (c->Open(ownerId, targetId, name)) {
            void* mem = operator_new(0xc);
            if (mem != 0) {
                GameModeDialogData* d = (GameModeDialogData*)mem;
                d->GameModeDialogData::GameModeDialogData(c, force);
                return d;
            }
        }
    }
    return 0;
}
