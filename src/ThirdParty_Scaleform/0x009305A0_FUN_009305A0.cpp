struct Record { int unk0; unsigned char* state; unsigned char* payload; };
struct State { unsigned char type; unsigned char pad[3]; unsigned value; };
struct Payload { unsigned char pad[0x4c]; unsigned char value; };
struct StateOps { void FUN_00983360(); };
// FUNCTION: 0x009305A0
void FUN_009305A0(Record* record)
{
    unsigned char* raw = record->payload;
    Payload* payload = raw ? (Payload*)(raw - 0x10) : (Payload*)0;
    State* state = (State*)record->state;
    unsigned int value = payload->value;
    if (state->type >= 5)
        ((StateOps*)state)->FUN_00983360();
    state->value = value;
    state->type = 4;
}

