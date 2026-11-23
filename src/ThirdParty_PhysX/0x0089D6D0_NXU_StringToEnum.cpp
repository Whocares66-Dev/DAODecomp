namespace NXU { char* StringToEnum(int value); }
// FUNCTION: 0x0089D6D0
char* NXU::StringToEnum(int value) {
    char* result = 0;
    switch (value) {
    case 1: return "NX_CLOTH_MESH_DUMMY0";
    case 2: return "NX_CLOTH_MESH_DUMMY1";
    case 4: return "NX_CLOTH_MESH_DUMMY2";
    case 8: return "NX_CLOTH_MESH_DUMMY3";
    case 16: return "NX_CLOTH_MESH_DUMMY4";
    case 32: return "NX_CLOTH_MESH_DUMMY5";
    case 64: return "NX_CLOTH_MESH_DUMMY6";
    case 128: return "NX_CLOTH_MESH_DUMMY7";
    case 256: return "NX_CLOTH_MESH_TEARABLE";
    case 512: result = "NX_CLOTH_MESH_WELD_VERTICES"; break;
    }
    return result;
}

