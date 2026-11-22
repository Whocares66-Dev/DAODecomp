#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class StringAppendLong : public ECBase::ECString { public: void AppendLong(long); };
class AnimModel { public:
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void* FindModel(void*); };
class AnimModelLods { public: char pad0[4]; AnimModel* currentModel; };


class AnimBase { public:
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual bool SetTintMaskColors(void*, void*);
char pad0[0x14]; AnimModelLods* modelLods;
struct AddModelByName { static ECBase::ECString s_m1Suffix; };
bool AddModelByName(ECBase::ECString*, int);
};


#pragma strict_gs_check(on)
// FUNCTION: 0x00A5D070
bool AnimBase::AddModelByName(ECBase::ECString* name, int flag) {
 static int s_m1SuffixLength;


 AnimModel* model = modelLods->currentModel;
 if (model) {
  if (((ECBase::ECString&)name->Right(s_m1SuffixLength)) == AddModelByName::s_m1Suffix) {
   bool result = true;
   for (int i = 1; ; ++i) {
    int n = name->size() - s_m1SuffixLength + 1; ECBase::ECString s = name->Left(n);
    static_cast<StringAppendLong&>(s).AppendLong(i);
    void* p = modelLods->currentModel->FindModel(&s);
    if (!p) break;
    result &= SetTintMaskColors(p, (void*)flag);

   }
   return result;
  }
  void* p = modelLods->currentModel->FindModel(name);
  if (p) return SetTintMaskColors(p, (void*)flag);
 }
 return false;
}







