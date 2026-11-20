#include <string.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
class FeslGameInfo { public: TagFieldOwner* volatile owner; char gameId[64]; char sessionId[64]; int state; FeslGameInfo* FUN_004230A0(TagFieldOwner*); };
// Initializes game and session identifiers and state from tag fields.
// FUNCTION: 0x004230A0
FeslGameInfo* FeslGameInfo::FUN_004230A0(TagFieldOwner* p) {
 int storage[16]; char* buf = (char*)storage; owner=p; *(volatile char*)gameId=0; *(volatile char*)sessionId=0;
 int v=owner->FUN_0041FC40("gameId");
 if(v) DirtySDK::TagFieldGetString(v,buf,64,""); else strcpy(buf,"<InvalidGameId>");
 strncpy(gameId,buf,64);
 v=owner->FUN_0041FC40("state"); state=v ? DirtySDK::TagFieldGetNumber(v,-2) : -2;
 v=owner->FUN_0041FC40("sessionId"); if(v) { DirtySDK::TagFieldGetString(v,buf,64,""); strncpy(sessionId,buf,64); }

 return this;
}





