#include "CCObject.h"



class Commands {
public:
    char pad0[0x50];
    int unk50;
    int TakeItemStart(void* command, void* object);
};

struct TakeItemCommand {
    int pad0;
    CDataArrays* source;
};

// FUNCTION: 0x00743420
int Commands::TakeItemStart(void* command, void* object)
{
    CDataArrays* p = 0;
    if (object != 0) {
        if (((CCObject*)object)->objectType == 6) {
            p = new CDataArrays();
            p->SetObject(0, (*(CDataArrays**)((char*)command + 4))->GetObject(0));
            ((CCObject*)object)->AddSubAction(0xf, (int)p, 0, 0, 0);
            p = new CDataArrays();
            p->SetObject(0, (*(CDataArrays**)((char*)command + 4))->GetObject(0));
            ((CCObject*)object)->AddSubAction(0x27, (int)p, 0, 0, 0);
        }
        p = new CDataArrays(*(CDataArrays*)(command = ((TakeItemCommand*)command)->source));
        ((CCObject*)object)->AddSubAction(0x1f, (int)p, 0, 0, 0);
        return 1;
    }
    return 0;
}
