struct Data {
 int pad[2]; signed char* bytes;
 __forceinline unsigned Decode(unsigned offset, int& out) const {
  const signed char* b = bytes + offset;
  int v = b[0];
  if (!(v & 1)) { out = v >> 1; return 1; }
  out = (bytes[offset + 1] << 7) | ((v >> 1) & 0x7f); return 2;
 }
};
struct Reader { Data* data; int pos; short values[4]; void FUN_0095F220(int p); };
// Reads four variable-length signed values from the data buffer.
// FUNCTION: 0x0095F220
void Reader::FUN_0095F220(int p) {
 Data* d = data; pos=p;
 int v;
 pos += d->Decode(pos, v); values[0]=(short)v;
 pos += d->Decode(pos, v); values[1]=(short)v;
 pos += d->Decode(pos, v); values[2]=(short)v;
 pos += d->Decode(pos, v); values[3]=(short)v;
}
