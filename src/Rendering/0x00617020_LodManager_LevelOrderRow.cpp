// Candidate for 0x00617020 LodManager::LevelOrderRow.

extern char g_modelLodOrder;

class LodManager {
public:
    static char* LevelOrderRow(int row);
};

// FUNCTION: 0x00617020
char* LodManager::LevelOrderRow(int row)
{
    if (row == -1) {
        row = 0;
    }
    return &g_modelLodOrder + row * 0x10;
}
