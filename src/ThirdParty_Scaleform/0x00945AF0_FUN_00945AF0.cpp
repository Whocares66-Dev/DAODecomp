struct Result;

struct Stream {
    int unk0;
    unsigned unk4, unk8;
    int unkC, unk10, unk14;
    unsigned unk18;
    short* unk1C;
    int* unk20;
    float unk24;

    void FUN_00945AF0(Result* out, bool midpoint);
};

struct Result {
    float controlX, controlY, endX, endY;
    bool curved;
};

// Reads one path edge and optionally converts a straight edge to a midpoint curve.
// FUNCTION: 0x00945AF0
void Stream::FUN_00945AF0(Result* out, bool midpoint) {
    if (unk4 >= unk8)
        return;

    int dx, dy, ax, ay;
    bool curved;
    if (unk1C) {
        if (unk18 > 0x8000) {
            unk14 = *unk1C++;
            unk18 = 1;
        }
        if (unk18 & unk14) {
            dx = *unk1C++;
            dy = *unk1C++;
            ax = *unk1C++;
            ay = *unk1C++;
            curved = true;
        } else {
            dx = *unk1C++;
            dy = *unk1C++;
            curved = false;
        }
    } else {
        if (!unk18) {
            unk14 = *unk20++;
            unk18 = 1;
        }
        if (unk18 & unk14) {
            dx = *unk20++;
            dy = *unk20++;
            ax = *unk20++;
            ay = *unk20++;
            curved = true;
        } else {
            dx = *unk20++;
            dy = *unk20++;
            curved = false;
        }
    }

    if (curved) {
        out->controlX = (unkC + dx) * unk24;
        out->controlY = (unk10 + dy) * unk24;
        out->endX = (ax + dx + unkC) * unk24;
        out->endY = (unk10 + ay + dy) * unk24;
        out->curved = true;
        unkC += ax + dx;
        unk10 += ay + dy;
        ++unk4;
        unk18 <<= 1;
    } else {
        out->endX = (unkC + dx) * unk24;
        out->endY = (unk10 + dy) * unk24;
        if (midpoint) {
            out->controlX = (float)((unkC + dx * 0.5) * unk24);
            out->controlY = (float)((unk10 + dy * 0.5) * unk24);
            out->curved = true;
        } else {
            out->curved = false;
        }
        unk10 += dy;
        ++unk4;
        unkC += dx;
        unk18 <<= 1;
    }
}
