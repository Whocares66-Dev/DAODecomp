#include <string.h>
void* operator_new(unsigned int size);
void operator delete(void* p);
class CResGFF {
public:
 virtual ~CResGFF();
 int pad0[5];
 int unk18;
 int* unk1C;
 int pad1[11];
 int* unk4C;
 int unk50;
 int unk54;
 void* AllocListIndices(int oldOffset, unsigned int oldSize, int newSize);
};
// FUNCTION: 0x00A368A0
void* CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
 int* piVar2 = unk1C;
 if (piVar2 != 0 && unk4C != 0) {
  int iVar4 = piVar2[0xd];
  if (iVar4 == (int)(oldSize + oldOffset)) iVar4 = oldOffset;
  int endOff = iVar4 + newSize;
  if ((unsigned int)endOff >= (unsigned int)unk50) {
   unk50 = unk18 + iVar4 + newSize;
   unk18 = unk18 + unk18;
   void* dst = operator_new(unk50);
   memcpy(dst, unk4C, unk1C[0xd]);
   operator delete(unk4C);
   unk4C = (int*)dst;
  }
  if (iVar4 != oldOffset) {
   char* base = (char*)unk4C;
   memcpy(base + iVar4, base + oldOffset, oldSize);
   unk54 += oldSize;
  }
  unk1C[0xd] = endOff;
  return (char*)unk4C + iVar4;
 }
 return 0;
}
