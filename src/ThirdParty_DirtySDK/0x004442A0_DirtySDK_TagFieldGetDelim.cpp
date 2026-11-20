namespace DirtySDK {
// FUNCTION: 0x004442A0
int TagFieldGetDelim(unsigned char* value, unsigned char* destination, int maxLen, unsigned char* defaultValue) {
 if (!value) {
  if (!defaultValue) return -1;
  int i=1;
  if (1 < maxLen) do {
   if (!*defaultValue) break;
   *destination++ = *defaultValue++;
   ++i;
  } while (i < maxLen);
  *destination=0;
  return i-1;
 }
 int i=1;
 unsigned char delim=0x21;
 if (1 < maxLen) do {
  unsigned char ch=*value;
  if (ch < delim) break;
  bool quoted=ch == 0x22;
  delim ^= quoted;
  *destination++=ch;
  ++i;
  ++value;
 } while (i < maxLen);
 *destination=0;
 return i-1;
}
}
