#pragma once
struct GASValue { unsigned char type; char pad[11]; GASValue* FUN_00983020(GASValue*, unsigned int) throw(); };
struct State {
 int a,b,c;
 void FUN_00980BA0(void*, unsigned char) throw();
 void FUN_00980BF0() throw();
 void FUN_00980E50(State*) throw();

};
struct RefThingCtor { int FUN_00983240(int) throw(); };
class GFxLogConstants {};
template<class T> class GFxLogBase : public GFxLogConstants { public: virtual ~GFxLogBase() throw() {} virtual bool vf04() { return true; } };
class GASFnCall : public GFxLogBase<GASFnCall> {
public:
 int unk04, unk08;
 State unk0C;
 unsigned int unk18;
 int unk1C, unk20;
 virtual ~GASFnCall();
 GASFnCall(int,int,int,int,int);
 GASFnCall(int,GASValue*,unsigned int,int,int);
 virtual bool vf04();
};



