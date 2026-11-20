struct Result { void* begin; int value; bool valid; };
struct Data { int unk0; int* unk4; };
struct Container { int unk0; Data data; int unkC; void FUN_004CD5E0(Result* result); };
// Sets a result from the first stored value when present.
// FUNCTION: 0x004CD5E0
void Container::FUN_004CD5E0(Result* result) {
    if (unkC == 0) { ((Result* volatile&)result)->valid = false; return; }
    Data* p = &data;
    int value = *p->unk4;
    result->begin = p;
    result->value = value;
    result->valid = true;
}
