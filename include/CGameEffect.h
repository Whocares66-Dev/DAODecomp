#pragma once

class CDataArrays { public:
 CDataArrays();
 int storage[8];
 int GetInteger(unsigned int);
 int GetFlag(unsigned int); void SetInteger(int, int); };
class CGameEffect : public CDataArrays { public:
 int GetAnimationPriority();
 bool IsSync();
 unsigned int GetDword_0x34();
 static unsigned int __cdecl DefineSaveStruct(void*);
 static void SetCreatorFromObjectId(CGameEffect*, int);
 CGameEffect(int); void SetCreator(int);
 char pad0[0x28 - sizeof(CDataArrays)]; int durationType; int duration; char pad30[0x18]; int invalid; char pad2[8]; CDataArrays arrays; char pad74[8];
};
