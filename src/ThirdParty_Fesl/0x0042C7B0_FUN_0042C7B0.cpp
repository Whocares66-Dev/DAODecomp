#include <stdio.h>
class FeslBuf { public: char pad[0x18]; unsigned unk18; void Reset(); };
class FeslObject : public FeslBuf { public: void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); void FUN_00427C70(FeslObject*, const char*, unsigned, unsigned, int, int); void FUN_0042C7B0(FeslObject*, const char*, struct Event*, unsigned*, unsigned); };
struct Event { unsigned lo, hi; char type[64]; unsigned time; char pad[4]; };
extern const char* DAT_00BF1964;
// Serializes events and their attributes into a Fesl object.
// FUNCTION: 0x0042C7B0
void FeslObject::FUN_0042C7B0(FeslObject* obj, const char* session, Event* events, unsigned* attributes, unsigned count) {
 int storage[16], valueStorage[8], attrStorage[8];
 char* buf = (char*)storage; char* value = (char*)valueStorage; char* attr = (char*)attrStorage;
 const char* txn = DAT_00BF1964;
 obj->Reset(); obj->unk18 = 0x6773756d;
 obj->FUN_00424690("TXN", txn);
 obj->FUN_00424690("sessionId", session);
 obj->FUN_00424580("events.[]", count);
 unsigned i = 0;
 if (i < count) {
 unsigned* t = &events->time;
 do {
  sprintf(buf, "events.%d.userId", i);
  sprintf(value, "%I64d", t[-18], t[-17]);
  obj->FUN_00424690(buf, value);
  sprintf(buf, "events.%d.eventType", i);
  obj->FUN_00424690(buf, (char*)(t - 16));
  sprintf(buf, "events.%d.eventTime", i);
  obj->FUN_00424580(buf, *t);
  sprintf(attr, "events.%d.attributes", i);
  FUN_00427C70(obj, attr, attributes[i*2+1], attributes[i*2], 0, 0);
  ++i; t += 20;
 } while (i < count);
 }
}


