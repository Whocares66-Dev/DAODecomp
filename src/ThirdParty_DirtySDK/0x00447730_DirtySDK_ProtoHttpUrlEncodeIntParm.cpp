namespace DirtySDK {
int ds_snzprintf(char*, int, const char*, ...);
// FUNCTION: 0x00447730
int ProtoHttpUrlEncodeIntParm(char* dst, int size, const char* name, int value) {
 int storage[8];
 char* buf = (char*)storage;
 ds_snzprintf(buf, 32, "%d", value);
 const char* p = buf;
 --size;
 while (*dst && size > 0) { ++dst; const char* p = buf;
 --size; }
 while (*name && size > 0) { *dst++ = *name++; const char* p = buf;
 --size; }
 while (*p && size > 0) { *dst++ = *p++; const char* p = buf;
 --size; }
 *dst = 0;
 return 0;
}
}

