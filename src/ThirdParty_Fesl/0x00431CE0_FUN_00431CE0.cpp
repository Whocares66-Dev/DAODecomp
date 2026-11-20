struct FeslContext;
struct FeslListener {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Notify(void*, FeslContext*);
};
struct FeslContext { char pad0[0x33c0]; FeslListener* listener; };
struct FeslConnection { char pad0[0xe0]; FeslContext* context; void FUN_00428940(); };
struct FeslObject { char pad0[0x2c]; int unk2C; char pad30[0x44]; int unk74; char pad78[8]; FeslConnection* connection; };
struct FeslWrapper { int unk0; FeslObject* object; };
// Sets the object's state and notifies its listener before updating the connection.
// FUNCTION: 0x00431CE0
void __fastcall FUN_00431CE0(FeslWrapper* self, void*, int unused) {
    self->object->unk74 = 2;
    FeslObject* object = self->object;
    void* value = object ? &object->unk2C : 0;
    FeslContext* context = self->object->connection->context;
    context->listener->Notify(value, context);
    self->object->connection->FUN_00428940();
}

