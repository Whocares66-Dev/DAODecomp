struct ScaleformNode { int pad[4]; void Add(int object, const char* key, int* value); };
struct ScaleformWrapper {
    int pad[4];
    void SetProperties(int object, int* values);
};
// Forwards x, y, width, and height properties to the Scaleform node at +0x10.\n// FUNCTION: 0x009A6040
void ScaleformWrapper::SetProperties(int object, int* values) {
    ScaleformNode* target = (ScaleformNode*)((char*)this + 0x10);
    target->Add(object, "x", values);
    target->Add(object, "y", (int*)((char*)values + 0x10));
    target->Add(object, "width", (int*)((char*)values + 0x20));
    target->Add(object, "height", (int*)((char*)values + 0x30));
}


