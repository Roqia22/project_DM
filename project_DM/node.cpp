#include "node.h"
#include <map>
#include <iostream>
using namespace std;

node::node(char i, node* p) {
    this->item = i;
    this->sup_count = 1;
    this->parent = p;
}

node* node::add(char c) {
    if (children.find(c) != children.end()) {  //exsit just counter it else add
        children[c]->sup_count++;
        return children[c];
    }
    else {
        node* child = new node(c, this);
        children[c] = child;
        return child;
    }
}
