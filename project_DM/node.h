#pragma once
#include <iostream>
#include <vector>
#include <map>
using namespace std;

class node {
public:
    char item;                      
    int sup_count;                       
    node* parent;                  
    map<char, node*> children;    

    node(char i, node* p =NULL);
    node* add(char childItem);
   
};
