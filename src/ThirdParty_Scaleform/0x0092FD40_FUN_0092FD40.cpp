struct Result { int unk0[3]; int unkC; };
struct Receiver { Result* FUN_009804B0(char* key); };
struct Data { char pad[0x22c]; Receiver receiver; };
struct ScaleformObject { Data* data; Result** FUN_0092FD40(Result** out, char* key); };
// Writes the lookup result to the output and increments its reference count.
// FUNCTION: 0x0092FD40
Result** ScaleformObject::FUN_0092FD40(Result** out, char* key) {
    Data* p = data + 0; 
    p = (Data*)((char*)p + 0x10);
    Result* result = p->receiver.FUN_009804B0(key);
    ++result->unkC;
    *out = result;
    return out;
}
