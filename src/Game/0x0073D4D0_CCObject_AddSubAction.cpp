#include "SubActionPool.h"  // verified class header (tools/adopt.py)


class CSSubActionHandler {
public:
    int pad0;
    SubActionPool pool;
};

class AIMaster {
public:
    int pad0[0x1c];
    CSSubActionHandler* subActionHandler;
};

class CClientExoApp {
public:
    int pad0[0x6b];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void LinkSubAction(void* subAction, unsigned char front);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

// FUNCTION: 0x0073D4D0
void CCObject::AddSubAction(int a, int b, int front, unsigned char c, int d)
{
    CSSubActionHandler* h = g_clientExoApp->aiMaster->subActionHandler;
    int* subAction = (int*)h->pool.New();
    subAction[0] = a;
    subAction[7] = b;
    *(unsigned char*)(subAction + 1) = c;
    subAction[5] = d;
    LinkSubAction(subAction, front);
}
