class ScriptDebugger {
public:
 int FindLine(int offset, int exact);
 int pad0[0x68/4];
 int lineCount;
 int unk6C, unk70;
 int* lines;
};
// FUNCTION: 0x00A3D4C0
int ScriptDebugger::FindLine(int offset, int exact)
{
 int count = lineCount;
 int i = 0;
 int step = count >> 1;
 while (i >= 0 && i < count) {
  int le = lines[i] <= offset;
  int lt;
  if (i >= count - 1) lt = 1;
  else lt = lines[i+1] > offset;
  if (le == 1 && lt == 1) {
   if (exact == 1 && lines[i] != offset) return -1;
   return i;
  }
  if (lt == 0) { i += step; step >>= 1; }
  else if (le == 0) { i -= step; step >>= 1; }
  if (step < 1) step = 1;
 }
 if (i < 0) return 0;
 return count - 1;
}
