struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void Init(); };
struct RecordData { int type; int kind; char data[1]; };
#pragma pointers_to_members(full_generality, multiple_inheritance)
class OnlineFeatures { public: void FUN_00436410(void*, int); }; typedef void (OnlineFeatures::*MemberCallback)(void*, int);
class FUN_00433700_Class { public: void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int); };
class Service { public: virtual FUN_00433700_Class* run(); };
class Source { public:
virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(FeslFields*);
};
class Manager { public: virtual void f00(); virtual Service* f04(); char pad[0x68]; Source* source; };
struct Context { char pad[0x80]; Manager* manager; };
struct FUN_004244C0_Class { void Init(); };
class FUN_00436840_Class { public: char pad0[4]; Context* context; char pad8[0x18]; char flag; void FUN_00435730(RecordData*); void FUN_00435840(char*); void FUN_00436840(RecordData*); };
// Handles a FESL response and dispatches its result.
// FUNCTION: 0x00436840
void FUN_00436840_Class::FUN_00436840(RecordData* input) {
 int zero = 0;
 RecordData* p = input ? (RecordData*)((unsigned)input & ((int)(input->type != 6) - 1)) : 0;
 int kind = p ? p->kind : zero;
 flag = zero;
 switch(kind) {
 case 0: { int buffer[32]; FeslFields fields; fields.FUN_00424460((unsigned char*)buffer, 128); context->manager->source->f64(&fields); MemberCallback method = &OnlineFeatures::FUN_00436410; context->manager->f04()->run()->FUN_00433700(&fields, (OnlineFeatures*)this, method, zero, 10000); ((FUN_004244C0_Class*)&fields)->Init(); break; }
 case 1: FUN_00435730((RecordData*)p->data); break;
 case 2: FUN_00435840((char*)p + 0x54); break;
 }
}


