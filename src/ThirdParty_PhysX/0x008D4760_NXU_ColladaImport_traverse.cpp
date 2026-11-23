namespace NXU {
struct Node { int pad[5]; int unk14; Node* child; int unk1c; char* name; int unk24; Node* next; };
struct Entry { Node* node; int element; };
class ColladaImport {
public:
 int pad0[4]; int depth; Entry entries[64]; int current;
 void ProcessNode(int, char*, int, Node*);
 int getELEMENT(char*);
 bool isBlock(int);
 void closeNode(Node*);
 void traverse(Node*, int);
};
// FUNCTION: 0x008D4760
void ColladaImport::traverse(Node* node, int level) {
 ProcessNode(node->unk14, node->name + 8, level, node);
 for (Node* p = node->child; p; p = p->next) {
  if (!p->child) ProcessNode(p->unk14, p->name + 8, level, p);
  else {
   int element = getELEMENT(p->name + 8);
   if (isBlock(element)) {
    if (depth < 64) { entries[depth].node = p; entries[depth].element = element; ++depth; }
    current = element;
   }
   traverse(p, level + 1);
   closeNode(p);
   if (isBlock(getELEMENT(p->name + 8)) && depth) {
    --depth;
    if (depth) { entries[depth].element = 0x6f; entries[depth].node = 0; current = entries[depth-1].element; }
    else current = 0x6f;
   }
  }
 }
}
}
