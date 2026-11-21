namespace DirtySDK {
extern char DAT_00AE5EE5[];
// FUNCTION: 0x00445E80
int Base64Decode(int len, const char* input, char* output) {
 int pos=0;
 if (len % 4) return false;
 if (len) {
 input++;
 do {
  char a=input[-1], b=input[0], c=input[1], d=input[2];
  if (a<'+' || b<'+' || c<'+' || d<'+' || a>'z' || b>'z' || c>'z' || d>'z') return false;
  len-=4;
  a=DAT_00AE5EE5[a]; b=DAT_00AE5EE5[b]; c=DAT_00AE5EE5[c]; d=DAT_00AE5EE5[d];
  if (a<0 || b<0) return false;
  if (c>=0 && d>=0) {
   output[pos]=(b>>4 & 3) | (a<<2);
   output[pos+1]=(c>>2 & 63) | (b<<4);
   output[pos+2]=(c<<6) | d;
   pos+=3; input+=4;
  } else if (input[1]=='=' && input[2]=='=') {
   output[pos]=(b>>4 & 3) | (a<<2);
   return len==0;
  } else if (c>=0 && input[2]=='=') {
   output[pos]=(b>>4 & 3) | (a<<2);
   output[pos+1]=(c>>2 & 63) | (b<<4);
   return len==0;
  }
 } while (len);
 }
 return true;
}
}


