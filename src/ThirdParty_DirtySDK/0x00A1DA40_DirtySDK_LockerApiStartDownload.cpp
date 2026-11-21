#include <string.h>
namespace DirtySDK {
struct LockerFile { char name[0x100]; char game[0x40]; char type[0x10]; char idnt[0x2c]; int size; char rest[0x14]; };
struct LockerApi { void* http; char pad4[8]; char url[0x100]; char key[0xc0]; char pers[0x60]; int count; char pad230[0xc]; LockerFile files[1]; };
int ds_snzprintf(char*, int, const char*, ...);
int ProtoHttpUrlEncodeStrParm(char*, int, const char*, const char*);
int ProtoHttpUrlEncodeIntParm(char*, int, const char*, int);
int ProtoHttpGet(void*, const char*, int);
__forceinline LockerFile* FindFile(LockerApi* api, int id) {
 for (int i = 0; i < api->count; ++i) {
  if (*(int*)((char*)&api->files[i] + 0x190) == id) return &api->files[i];
 }
 return 0;
}
// FUNCTION: 0x00A1DA40
void LockerApiStartDownload(LockerApi* api, int id) {
 int buffer[128];
 char* url = (char*)buffer;
 if (*(int*)((char*)api + 0x62ee0) == 0) {
  LockerFile* file = FindFile(api, id);
   if (file) {
    *(LockerFile*)((char*)api + 0x62ccc) = *file;
    *(int*)((char*)api + 0x62e60) = id;
    *(int*)((char*)api + 0x62e9c) = 0;
    ds_snzprintf(url, 512, "%s?site=easo&cmd=%s&lkey=%s", api->url, "get", api->key);
    ProtoHttpUrlEncodeStrParm(url, 512, "&pers=", api->pers);
    ProtoHttpUrlEncodeStrParm(url, 512, "&name=", file->name);
    ProtoHttpUrlEncodeStrParm(url, 512, "&type=", file->type);
    ProtoHttpUrlEncodeStrParm(url, 512, "&game=", file->game);
    ProtoHttpUrlEncodeStrParm(url, 512, "&idnt=", file->idnt);
    ProtoHttpUrlEncodeIntParm(url, 512, "&vers=", *(int*)((char*)api + 0x62e54));
    *(int*)((char*)api + 0x62e8c) = file->size;
    if (ProtoHttpGet(api->http, url, 0) >= 0) *(int*)((char*)api + 0x62ee0) = 4;
   }
 }
}
}
