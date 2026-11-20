struct Event { int type; int unk4; short unk8; char unkA, unkB, unkC, unkD; };
class GFxButtonCharacter {
public:
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 virtual void v12();
 virtual void v13();
 virtual void v14();
 virtual void v15();
 virtual char* vfunction17();
 virtual void v17();
 virtual void v18();
 virtual void v19();
 virtual void v20();
 virtual void v21();
 virtual void v22();
 virtual void v23();
 virtual void v24();
 virtual void v25();
 virtual void v26();
 virtual void v27();
 virtual void v28();
 virtual void v29();
 virtual void v30();
 virtual void v31();
 virtual void v32();
 virtual void v33();
 virtual void v34();
 virtual void v35();
 virtual void v36();
 virtual void v37();
 virtual void v38();
 virtual void v39();
 virtual void v40();
 virtual void v41();
 virtual void v42();
 virtual void v43();
 virtual void v44();
 virtual void v45();
 virtual void v46();
 virtual void v47();
 virtual void v48();
 virtual void v49();
 virtual void v50();
 virtual void v51();
 virtual void v52();
 virtual void v53();
 virtual void v54();
 virtual void vfunction56(Event*);
 bool FUN_009703B0(int, int);
};
// Dispatches an event when the associated state allows it.
// FUNCTION: 0x009703B0
bool GFxButtonCharacter::FUN_009703B0(int, int) {
 char* state = vfunction17();
 if (state[0xab4] && state[0xae6] != 1) {
 Event e; e.unk4=0; e.unk8=0; e.unkA=0; e.unkC=0; e.unkD=0; e.type=0x4000; e.unkB=-1; vfunction56(&e);
 }
 return true;
}
