#include "CCObject.h"


class CCommand {
public:
    int unk0;
    CDataArrays* data;
};

__forceinline CDataArrays* CommandData(CCommand* c)
{
    return c->data;
}

class Commands {
public:
    int FlyStart(CCommand* command, CCObject* object);
};

// FUNCTION: 0x00742C30
int Commands::FlyStart(CCommand* command, CCObject* object)
{
    if (object->GetCreature() != 0) {
        CDataArrays* b = new CDataArrays(*CommandData(command));
        object->AddSubAction(0x2f, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}
