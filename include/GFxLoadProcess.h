#pragma once
#include <intrin.h>
struct Ref;
struct RefVtable { void (__fastcall *addRef)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int pad[2]; RefVtable* vt; };
struct Input { int pad[7]; Ref* ref; };
struct OwnerData { char pad[0x14]; int value; };
struct Owner { char pad[0x18]; OwnerData* data; };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxTask : public GRefCountBase<GFxTask> { public: int padTask[2]; virtual ~GFxTask() throw() {} virtual void vfunction2_for_GFxLoaderTask(); virtual void FUN_0091F010(char); };
class GFxLoaderTask : public GFxTask { public: GFxLoaderTask(Owner*, int) throw(); virtual ~GFxLoaderTask() throw() {} void FUN_0091D370(void*, int); int padLoader; };
class GFxLogConstants {};
template<class T> class GFxLogBase : public GFxLogConstants { public: GFxLogBase() { _ReadWriteBarrier(); } virtual ~GFxLogBase() throw() {} virtual bool vf04() { return true; } };
class GFxStreamExt { public: char pad[0x284]; GFxStreamExt() throw(); };
class GFxLoadTask;
class GFxLoadChild;
class GFxLoadProcess : public GFxLoaderTask, public GFxLogBase<GFxLoadProcess> {
public:
 int unk20;
 union { int unk24; GFxLoadTask* task; };
 union { Ref* unk28; GFxLoadChild* child; GFxLoaderTask* loader; };
 Input* unk2C; GFxStreamExt stream;
 int unk2B4, unk2B8, unk2BC, unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC, unk2E0, unk2E4, unk2E8;
 volatile unsigned unk2EC, unk2F0, unk2F4, unk2F8, unk2FC, unk300, unk304, unk308, unk30C; int unk310;
 GFxLoadProcess(Input*, Owner*, int) throw(); virtual ~GFxLoadProcess() throw();
 virtual void vfunction2_for_GFxLoaderTask();
 virtual void FUN_0091F010(char p);
};

