class CNetLayerWindow {
public:
    static int __stdcall IsInWrappedRange(unsigned int lo, unsigned int x, unsigned int hi);
};

// FUNCTION: 0x00A418C0
int __stdcall CNetLayerWindow::IsInWrappedRange(unsigned int lo, unsigned int x, unsigned int hi)
{
    if (((lo > x) || (x >= hi)) && ((hi >= lo) || (lo > x)) && ((x >= hi) || (hi >= lo))) {
        return 0;
    }
    return 1;
}
