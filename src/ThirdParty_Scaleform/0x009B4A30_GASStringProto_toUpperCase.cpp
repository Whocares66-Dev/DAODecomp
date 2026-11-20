struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct Data : RefObj {};
struct Holder { Data** FUN_00980750(Data** volatile out); };
struct Value { unsigned char type; char pad[3]; Data* data; void FUN_00983360(); };
struct Args { int unk0; Value* result; char* object; bool FUN_00982E20(int); };
bool __fastcall FUN_00982E20(void*, void*, int);
class FUN_00982E40 { public: void Run(const char*, int, int); };
class GASStringProto { public: static void toUpperCase(Args*); };
// FUNCTION: 0x009B4A30
void GASStringProto::toUpperCase(Args* args) {
    if (!args->FUN_00982E20(8)) {
        ((FUN_00982E40*)args)->Run("String", 0, 0);
        return;
    }
    char* obj = args->object ? args->object - 0x10 : 0;
    Data* temp;
    Data** result = ((Holder*)(obj + 0x30))->FUN_00980750(&temp);
    Value* value = args->result;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 5;
    value->data = *result;
    ++value->data->refs;
    Data* release = temp;
    --release->refs;
    int* refs = &release->refs;
    if (*refs == 0) release->FUN_009802B0();
}


