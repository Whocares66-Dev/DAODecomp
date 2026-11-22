namespace GUI {
class GUIPaperdoll {
public:
    int GetHeroRaceGenderIndex();
    void GetMorphSliderScales(int id, float* lo, float* hi);
};
}

// FUNCTION: 0x007FDD00
void GUI::GUIPaperdoll::GetMorphSliderScales(int id, float* lo, float* hi)
{
    *lo = 1.0f;
    *hi = 1.0f;
    switch (GetHeroRaceGenderIndex()) {
    case 0:
        switch (id) {
        case 33: *lo = 1.0f; *hi = 0.4f; break;
        case 0:  *lo = 0.8f; *hi = 0.8f; break;
        case 2:  *lo = 0.8f; *hi = 1.0f; break;
        case 4:  *lo = 0.8f; *hi = 1.0f; break;
        case 6:  *lo = 0.5f; *hi = 0.3f; break;
        case 11: *lo = 0.4f; *hi = 1.0f; break;
        case 12: *lo = 0.5f; *hi = 0.4f; break;
        case 14: *lo = 1.0f; *hi = 0.5f; break;
        case 15: *lo = 1.0f; *hi = 0.4f; break;
        case 17: *lo = 1.0f; *hi = 0.8f; break;
        case 18: *lo = 0.8f; *hi = 0.8f; break;
        case 19: *lo = 1.0f; *hi = 0.6f; break;
        case 20: *lo = 0.8f; *hi = 1.0f; break;
        case 21: *lo = 0.6f; *hi = 0.4f; break;
        case 22: *lo = 1.0f; *hi = 0.6f; break;
        case 23: *lo = 0.8f; *hi = 1.0f; break;
        case 24: *lo = 0.5f; *hi = 0.6f; break;
        case 25: *lo = 1.0f; *hi = 0.8f; break;
        case 26: *lo = 0.8f; *hi = 1.0f; break;
        case 27: *lo = 0.4f; *hi = 1.0f; break;
        case 28: *lo = 0.8f; *hi = 0.8f; break;
        case 29: *lo = 0.6f; *hi = 0.6f; break;
        case 31: *lo = 1.0f; *hi = 0.6f; break;
        case 32: *lo = 0.2f; *hi = 1.0f; break;
        }
        break;
    case 1:
        switch (id) {
        case 33: *lo = 0.6f; *hi = 0.4f; break;
        case 0:  *lo = 0.6f; *hi = 0.6f; break;
        case 2:  *lo = 0.6f; *hi = 0.6f; break;
        case 4:  *lo = 0.6f; *hi = 1.0f; break;
        case 6:  *lo = 0.5f; *hi = 0.3f; break;
        case 12: *lo = 0.5f; *hi = 0.4f; break;
        case 13: *lo = 1.0f; *hi = 0.7f; break;
        case 14: *lo = 1.0f; *hi = 0.5f; break;
        case 16: *lo = 0.8f; *hi = 0.8f; break;
        case 17: *lo = 0.8f; *hi = 0.6f; break;
        case 18: *lo = 0.8f; *hi = 0.6f; break;
        case 19: *lo = 0.6f; *hi = 0.6f; break;
        case 20: *lo = 0.6f; *hi = 0.8f; break;
        case 21: *lo = 0.6f; *hi = 0.6f; break;
        case 22: *lo = 0.6f; *hi = 0.6f; break;
        case 23: *lo = 0.2f; *hi = 0.8f; break;
        case 24: *lo = 0.5f; *hi = 0.6f; break;
        case 25: *lo = 0.6f; *hi = 0.6f; break;
        case 26: *lo = 0.2f; *hi = 0.8f; break;
        case 27: *lo = 0.3f; *hi = 0.8f; break;
        case 28: *lo = 0.6f; *hi = 0.8f; break;
        case 29: *lo = 0.3f; *hi = 1.0f; break;
        case 31: *lo = 0.6f; *hi = 1.0f; break;
        case 32: *lo = 0.2f; *hi = 1.0f; break;
        }
        break;
    case 2:
        switch (id) {
        case 33: *lo = 1.0f; *hi = 0.4f; break;
        case 0:  *lo = 0.8f; *hi = 0.6f; break;
        case 6:  *lo = 0.3f; *hi = 0.3f; break;
        case 12: *lo = 1.0f; *hi = 0.4f; break;
        case 14: *lo = 0.1f; *hi = 0.5f; break;
        case 21: *lo = 1.0f; *hi = 0.5f; break;
        case 24: *lo = 0.6f; *hi = 0.8f; break;
        }
        break;
    case 3:
        switch (id) {
        case 33: *lo = 0.6f; *hi = 1.0f; break;
        case 0:  *lo = 0.8f; *hi = 0.6f; break;
        case 2:  *lo = 0.8f; *hi = 1.0f; break;
        case 6:  *lo = 0.6f; *hi = 0.3f; break;
        case 12: *lo = 1.0f; *hi = 0.5f; break;
        case 14: *lo = 1.0f; *hi = 0.5f; break;
        case 17: *lo = 1.0f; *hi = 0.6f; break;
        case 18: *lo = 0.6f; *hi = 0.8f; break;
        case 21: *lo = 0.8f; *hi = 0.6f; break;
        case 22: *lo = 0.6f; *hi = 1.0f; break;
        case 23: *lo = 0.3f; *hi = 0.6f; break;
        case 24: *lo = 0.5f; *hi = 0.6f; break;
        case 25: *lo = 0.6f; *hi = 1.0f; break;
        case 26: *lo = 0.3f; *hi = 1.0f; break;
        case 27: *lo = 0.3f; *hi = 1.0f; break;
        case 28: *lo = 0.6f; *hi = 1.0f; break;
        case 29: *lo = 0.3f; *hi = 1.0f; break;
        }
        break;
    case 4:
        switch (id) {
        case 33: *lo = 0.8f; *hi = 0.2f; break;
        case 0:  *lo = 0.8f; *hi = 0.8f; break;
        case 2:  *lo = 0.7f; *hi = 0.6f; break;
        case 4:  *lo = 0.8f; *hi = 0.8f; break;
        case 6:  *lo = 0.5f; *hi = 0.3f; break;
        case 11: *lo = 0.4f; *hi = 1.0f; break;
        case 12: *lo = 0.5f; *hi = 0.4f; break;
        case 14: *lo = 1.0f; *hi = 0.5f; break;
        case 16: *lo = 1.0f; *hi = 0.8f; break;
        case 17: *lo = 1.0f; *hi = 0.6f; break;
        case 18: *lo = 0.8f; *hi = 0.8f; break;
        case 19: *lo = 1.0f; *hi = 0.6f; break;
        case 20: *lo = 0.6f; *hi = 1.0f; break;
        case 21: *lo = 0.6f; *hi = 0.8f; break;
        case 22: *lo = 0.6f; *hi = 1.0f; break;
        case 24: *lo = 0.5f; *hi = 0.6f; break;
        case 25: *lo = 0.6f; *hi = 0.6f; break;
        case 26: *lo = 0.5f; *hi = 0.8f; break;
        case 27: *lo = 0.5f; *hi = 0.8f; break;
        case 28: *lo = 0.6f; *hi = 0.6f; break;
        case 29: *lo = 0.4f; *hi = 0.6f; break;
        case 31: *lo = 1.0f; *hi = 0.6f; break;
        case 32: *lo = 0.4f; *hi = 1.0f; break;
        }
        break;
    case 5:
        switch (id) {
        case 33: *lo = 0.4f; *hi = 0.3f; break;
        case 0:  *lo = 0.6f; *hi = 0.6f; break;
        case 2:  *lo = 0.5f; *hi = 1.0f; break;
        case 4:  *lo = 0.6f; *hi = 0.6f; break;
        case 6:  *lo = 0.5f; *hi = 0.3f; break;
        case 11: *lo = 0.4f; *hi = 1.0f; break;
        case 12: *lo = 0.5f; *hi = 0.4f; break;
        case 14: *lo = 1.0f; *hi = 0.5f; break;
        case 16: *lo = 0.6f; *hi = 1.0f; break;
        case 17: *lo = 1.0f; *hi = 0.6f; break;
        case 18: *lo = 0.6f; *hi = 0.6f; break;
        case 19: *lo = 0.8f; *hi = 0.5f; break;
        case 20: *lo = 0.6f; *hi = 0.8f; break;
        case 21: *lo = 0.6f; *hi = 0.6f; break;
        case 22: *lo = 0.6f; *hi = 0.3f; break;
        case 23: *lo = 0.2f; *hi = 0.5f; break;
        case 24: *lo = 0.5f; *hi = 0.4f; break;
        case 25: *lo = 0.6f; *hi = 0.4f; break;
        case 26: *lo = 0.2f; *hi = 1.0f; break;
        case 27: *lo = 0.3f; *hi = 0.6f; break;
        case 28: *lo = 0.4f; *hi = 0.8f; break;
        case 29: *lo = 0.3f; *hi = 0.5f; break;
        case 32: *lo = 0.4f; *hi = 1.0f; break;
        }
        break;
    }
}
