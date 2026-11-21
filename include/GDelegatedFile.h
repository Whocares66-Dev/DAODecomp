#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk04, unk08, unk0C; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFileConstants {};
class GFile : public GRefCountBase<GFile>, public GFileConstants {
public:
 virtual ~GFile() throw();
 virtual int vf1() = 0; virtual int IsValid() = 0; virtual void v3() = 0; virtual void v4() = 0;
 virtual void Slot14() = 0; virtual void v6() = 0; virtual void slot7() = 0; virtual int v8() = 0;
 virtual int vf24(int) = 0; virtual int vfunction11(void*,void*) = 0; virtual int Slot11(int) = 0;
 virtual void unk30() = 0; virtual void v13() = 0; virtual int unk38(int) = 0; virtual void v15(int,int,int) = 0;
 virtual void v16(int) = 0; virtual int vf44(int) = 0; virtual void unk48() = 0;
};
class GDelegatedFile : public GFile {
public:
 GDelegatedFile();
 virtual ~GDelegatedFile() throw();
 virtual int vf1(); virtual int IsValid(); virtual void v3(); virtual void v4();
 virtual void Slot14(); virtual void v6(); virtual void slot7(); virtual int v8();
 virtual int vf24(int); virtual int vfunction11(void*,void*); virtual int Slot11(int);
 virtual void unk30(); virtual void v13(); virtual int unk38(int); virtual void v15(int,int,int);
 virtual void v16(int); virtual int vf44(int); virtual void unk48();
 union { GFile* pFile; GFile* delegatedFile; GFile* file; GFile* unk10; GFile* GFileConstants; };
};
