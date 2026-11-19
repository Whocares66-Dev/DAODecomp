// Candidate for 0x00510930 GUI::ScaleformManager::MapKeyCode.

namespace GUI {
class ScaleformManager {
public:
    static int __stdcall MapKeyCode(int key);
};
}

// FUNCTION: 0x00510930
int __stdcall GUI::ScaleformManager::MapKeyCode(int key) {
    static int s_keyMap[30];
    if (key - 0x41U > 0x19U && key - 0x70U > 0xeU && key - 0x60U > 9U) {
        int i = 0;
        int k = s_keyMap[0];
        while (k != 0) {
            if (key == k) {
                return s_keyMap[2 * i + 1];
            }
            i++;
            k = s_keyMap[2 * i];
        }
    }
    return key;
}
