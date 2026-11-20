struct ResourceDetails { int pad0[15]; float value; };
struct GFxResourceData { int pad0[7]; ResourceDetails* field1c; };
struct GFxSpriteDef { int pad0[4]; GFxResourceData* resource; float vfunction18(); };

// FUNCTION: 0x0096BE50
float GFxSpriteDef::vfunction18() { return resource->field1c->value; }
