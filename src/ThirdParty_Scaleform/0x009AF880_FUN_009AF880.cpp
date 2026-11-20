struct DataInit {
    volatile unsigned int w0; volatile float f04, f08, f0c, f10; volatile unsigned int w14;
    volatile float f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58;
    volatile unsigned int w5c; volatile unsigned char b60;
    DataInit();
};

// Initializes the Scaleform data block, including its -1.0f field at +0x48.
// FUNCTION: 0x009AF880
DataInit::DataInit()
    : w0(0), f04(0.0f), f08(0.0f), f0c(0.0f), f10(0.0f), w14(0),
      f18(0.0f), f1c(0.0f), f20(0.0f), f24(0.0f), f28(0.0f), f2c(0.0f),
      f30(0.0f), f34(0.0f), f38(0.0f), f3c(0.0f), f40(0.0f), f44(0.0f),
      f48(-1.0f), f4c(0.0f), f50(0.0f) {
    w5c = 0; f54 = 0.0f; b60 = 0; f58 = 0.0f;
}
