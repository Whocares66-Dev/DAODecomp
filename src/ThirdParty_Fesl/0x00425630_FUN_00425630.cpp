struct Node { Node *left, *right, *parent; unsigned char color; };
Node* FUN_00421160(Node*, Node*);
Node* FUN_004211B0(Node*, Node*);
// Removes a node from a red-black tree and rebalances it.
// FUNCTION: 0x00425630
void FUN_00425630(Node* node, Node* tree) {
 Node*& rootRef=tree->parent;
 Node*& leftmostRef=tree->right;
 Node*& rightmostRef=tree->left;
 Node *y = node, *x = 0, *p = 0;
 if (y->right == 0) x = y->left;
 else if (y->left == 0) x = y->right;
 else { y = y->left; while(y->right) y=y->right; x=y->left; }
 if (y == node) {
  p = y->parent;
  if (x) x->parent = p;
  if (node == rootRef) rootRef = x;
  else if (node == node->parent->right) node->parent->right = x;
  else node->parent->left = x;
  if (node == leftmostRef) {
   if (node->left) { Node* z=x; while(z->right) z=z->right; leftmostRef=z; }
   else leftmostRef = node->parent;
  }
  if (node == rightmostRef) {
   if (node->right) { Node* z=x; while(z->left) z=z->left; rightmostRef=z; }
   else rightmostRef = node->parent;
  }
 } else {
  ((Node* volatile&)node->right)->parent = y; y->right = node->right;
  if (y == node->left) p = y;
  else { p = y->parent; if (x) x->parent = p; p->right = x; y->left = node->left; node->left->parent = y; }
  if (node == rootRef) rootRef = y;
  else if (node == node->parent->right) node->parent->right = y;
  else node->parent->left = y;
  y->parent = node->parent;
  unsigned char c = y->color; y->color = node->color; node->color = c;
 }
 if(node->color == 1) {
 {
  if (x != rootRef) do {
   if (x && x->color != 1) break;
   if (x == p->right) {
    Node* w=p->left;
    if (w->color == 0) {
     w->color=1; w=p->left; p->color=0;
     Node* root=rootRef;
     p->left=w->right; if(w->right) w->right->parent=p;
     w->parent=p->parent;
     if(p==root) root=w; else if(p==p->parent->right) p->parent->right=w; else p->parent->left=w;
     w->right=p; p->parent=w; rootRef=root; w=p->left;
    }
    if ((!w->right || w->right->color==1) && (!w->left || w->left->color==1)) { w->color=0; x=p; p=p->parent; }
    else {
     if (!w->left || w->left->color==1) { w->right->color=1; w->color=0; rootRef=FUN_004211B0(w,rootRef); w=p->left; }
     w->color=p->color; p->color=1; if(w->left) w->left->color=1;
     rootRef=FUN_00421160(p,rootRef); break;
    }
   } else {
    Node* w=p->right;
    if(w->color==0) {
     w->color=1; w=p->right; p->color=0;
     Node* root=rootRef;
     p->right=w->left; if(w->left) w->left->parent=p;
     w->parent=p->parent;
     if(p==root) root=w; else if(p==p->parent->left) p->parent->left=w; else p->parent->right=w;
     w->left=p; p->parent=w; rootRef=root; w=p->right;
    }
    if ((!w->left || w->left->color==1) && (!w->right || w->right->color==1)) { w->color=0; x=p; p=p->parent; }
    else {
     if(!w->right || w->right->color==1) { w->left->color=1; w->color=0; rootRef=FUN_00421160(w,rootRef); w=p->right; }
     w->color=p->color; p->color=1; if(w->right) w->right->color=1;
     rootRef=FUN_004211B0(p,rootRef); break;
    }
   }
  } while (x != rootRef);
  if(x) x->color=1;
 }
}
}
