struct Edge { unsigned type; int x, y, cx, cy; };
typedef struct {
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    unsigned char unk24;
    int FUN_0095F3D0(int, Edge*);
    void FUN_00960A50(Edge*);
} Unnamed;
// Decodes an edge and accumulates its coordinates.
// FUNCTION: 0x00960A50
void Unnamed::FUN_00960A50(Edge* e) {
    unk20 += FUN_0095F3D0(unk20, e);
    switch (e->type) {
    case 0:
        unk10 += e->x;
        e->type = 2;
        e->x = unk10; e->y = unk14;
        break;
    case 1:
        unk14 += e->x;
        e->type = 2;
        e->x = unk10; e->y = unk14;
        break;
    case 2:
        unk10 += e->x; unk14 += e->y;
        e->x = unk10; e->y = unk14;
        break;
    case 3:
        unk10 += e->x; unk14 += e->y;
        e->x = unk10; e->y = unk14;
        unk10 += e->cx; unk14 += e->cy;
        e->cx = unk10; e->cy = unk14;
    }
    if (unk1C) --unk1C;
    if (!unk1C && unk24) unk4 = unk20;
}

