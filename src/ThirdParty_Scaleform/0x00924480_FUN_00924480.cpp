struct RefThing { int pad[3]; void Release(); };
struct WrappedThing { unsigned char tag; void Cleanup(); };
struct ScaleformThing { int unk0; RefThing* unk4; WrappedThing unk8; void Destroy(); };
// FUNCTION: 0x00924480
void ScaleformThing::Destroy() {
    if (unk8.tag >= 5) unk8.Cleanup();
    RefThing* p = unk4;
    --p->pad[3];
    if (p->pad[3] == 0) p->Release();
    unk0 = -2;
}

