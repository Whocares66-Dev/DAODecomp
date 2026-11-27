#include "PlaceableStateTable.h"
#include "G2DA.h"

// FUNCTION: 0x00A3BBB0
PlaceableStateTable::PlaceableStateTable(const ECBase::ECString& tableName)
    : name(tableName)
{
    useCount = 0;
    stateCount = 0;
    rows = 0;
    G2DA* g = new G2DA(tableName + L".GDA");
    if (g != 0 && g->Load()) {
        stateCount = g->GetRowCount();
        rows = new Row[stateCount];
        int col = g->FindColumn(0x86a27132);
        int base = stateCount + 2;
        int n3 = 0;
        if (col != -1) {
            n3 = (col - base) / 3;
            if (n3 >= 2) {
                n3 = 2;
            }
        }
        int val;
        for (int s = 0; s < stateCount; ++s) {
            Row* row = &rows[s];
            row->animations = new unsigned int[stateCount];
            row->animations[0] = 0;
            for (int j = 0; j < stateCount; ++j) {
                if (g->GetIntByIndices(s, j + 2, &val)) {
                    row->animations[j] = val;
                }
            }
            for (int a = 0; a < n3; ++a) {
                for (int b = 0; b < 3; ++b) {
                    if (g->GetIntByIndices(s, base + a * 3 + b, &val)) {
                        (&row->action0)[a * 3 + b] = (unsigned short)val;
                    }
                }
            }
            if (g->GetIntByIndices(s, col, &val)) {
                row->blockVis = (val != 0);
            }
        }
        delete g;
    }
}
