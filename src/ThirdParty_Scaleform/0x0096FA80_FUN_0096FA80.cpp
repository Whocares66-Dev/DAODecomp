struct ScaleformObject {
    int pad00[7];
    int field1C;
    int field20;
    int field24;
    int pad28[7];
    int field44;
    int field48;
    int field4C;
    int pad50[7];
    int field6C;
    int field70;
    int field74;
    int pad78[7];
    int field94;
    int field98;
    int field9C;

    ScaleformObject* FUN_0096FA80();
};

// Clears the object's pointer and state fields.
// FUNCTION: 0x0096FA80
ScaleformObject* ScaleformObject::FUN_0096FA80() {
    int zero = 0;
    ScaleformObject* self = this;
    self->field1C = zero;
    self->field44 = zero;
    self->field20 = zero;
    self->field24 = zero;
    self->field48 = zero;
    self->field4C = zero;
    self->field6C = zero;
    self->field70 = zero;
    self->field74 = zero;
    self->field94 = zero;
    self->field98 = zero;
    self->field9C = zero;
    return self;
}

