#include "CCObject.h"



class Commands {
public:
    char pad0[0x50];
    int unk50;
    int GiveItemStart(void* command, void* object);
};

struct GiveItemCommand {
    int pad0;
    CDataArrays* source;
};

// FUNCTION: 0x00743290
int Commands::GiveItemStart(void* command, void* object)
{
    CDataArrays* p = 0;
    CDataArrays* b = 0;
    if (object != 0) {
        if (((CCObject*)object)->objectType == 6) {
            p = new CDataArrays();
            p->SetObject(0, ((GiveItemCommand*)command)->source->GetObject(1));
            p->SetFloat(1, 0.0f);
            p->SetFloat(0, 0.1f);
            p->SetFloat(3, 0.5f);
            ((CCObject*)object)->AddSubAction(4, (int)p, 0, 0, 0);
            p = new CDataArrays();
            p->SetObject(0, ((GiveItemCommand*)command)->source->GetObject(1));
            ((CCObject*)object)->AddSubAction(0x27, (int)p, 0, 0, 0);
        }
        b = new CDataArrays(*(CDataArrays*)(command = ((GiveItemCommand*)command)->source));
        ((CCObject*)object)->AddSubAction(0x1e, (int)b, 0, 0, 0);
        return 1;
    }
    return 0;
}
