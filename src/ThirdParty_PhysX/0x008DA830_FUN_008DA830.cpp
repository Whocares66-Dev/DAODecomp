struct Item { char pad[0x20]; float value; };
extern Item** DAT_00C3EC30;
extern int DAT_00C3EC34;
// Finds the entry with the largest value above the threshold.
// FUNCTION: 0x008DA830
Item* FUN_008DA830(float threshold) {
    Item* best = 0;
    for (int i = 0; i < DAT_00C3EC34; ++i) {
        if (!best || (DAT_00C3EC30[i] && best->value < DAT_00C3EC30[i]->value)) best = DAT_00C3EC30[i];
    }
    if (best->value > threshold) return best;
    return 0;
}


