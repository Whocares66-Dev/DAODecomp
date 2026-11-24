#pragma once
// AIMaster: the client's AI level manager (CClientExoApp +0x1AC). Members as their callers use them; fields not yet read.
class CCObject;
class AIMaster {
public:
    int ClearAILevel(void* object);                        // 0x0064B240
    int SetAILevel(CCObject* object, unsigned int level);  // 0x0064B400
};
