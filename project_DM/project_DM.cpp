//بسم الله الرحمن الرحيم
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <set>
#include "node.h"
using namespace std;
map<int, vector<char>> Transactions; 
map<vector<char>, int> frequentItemsets; 
map<char, vector<node*>> All_Nodes;
int calc_support(vector<char> item) {
    int counter = 0;
    for (auto& t : Transactions) {
        set<char> s(t.second.begin(), t.second.end());
        bool find = true;
        for (char c : item) {
            if (s.find(c) == s.end()) {
                find = false;
                break;
            }
        }
        if (find) counter++;
    }

    return counter;
}
vector<char> Update_Transaction(vector<char> transaction, int min_support) {
    set<char> s(transaction.begin(), transaction.end());
    vector<char> v;
    for (char c : s) {
        if (calc_support({ c }) >= min_support)
            v.push_back(c);
    }
    sort(v.begin(), v.end(), [](char a, char b) {
        return calc_support({ a }) > calc_support({ b });
        });

    return v;
}
float calc_confidence(vector<char> first, vector<char> second) {

    vector<char> merge = first;
    merge.insert(merge.end(), second.begin(), second.end());

    int n1 = calc_support(merge);
    int n2 = calc_support(first);

    if (n2 == 0) return 0.0;
    float conf = float(n1) / float(n2);

    return conf;
}
float calc_lift(vector <char> first, vector <char> second) { // confidence(first,second) / support(second)
    int n1 = calc_support(second);
    float n2 = calc_confidence(first, second);
    float lift = n2 / float(n1);
    return lift;
}
void BuildFpTree(int min_support) {
    node* root = new node('*', NULL); 
    for (auto &trans : Transactions) {
      vector<char> update = Update_Transaction(trans.second,min_support);


      node* childNode = root;
      for (char c :update) {
          node* newChild = nullptr;

         
          if (childNode->children.find(c) != childNode->children.end()) {
              childNode->children[c]->sup_count++;
              newChild = childNode->children[c];
          }
          else {
              newChild = new node(c, childNode);
              childNode->children[c] = newChild;

     
              All_Nodes[c].push_back(newChild);
          }

          childNode = newChild; 
      }
    }
}
void ConditionalPatternBase(char item, map<vector<char>, int>& pattern) {
        for (node* n : All_Nodes[item]) {
            int support = n->sup_count; 
            vector<char> path;
            node* ParentNode = n->parent;
           //while not root
            while (ParentNode != NULL && ParentNode->item != '*') { 
                path.push_back(ParentNode->item);
                ParentNode = ParentNode->parent;
            }
    
            if (!path.empty()) {
                reverse(path.begin(), path.end()); 
                pattern[path] += support;
            }
        }
    }
vector<char> unique_itemset(char baseItem, int min_support) {
    set<char> unique;
    map<vector<char>, int> conditionalPattern;

  
    ConditionalPatternBase(baseItem, conditionalPattern);
    for (auto& path : conditionalPattern) {
        for (char item : path.first) {
            unique.insert(item);
        }
    }

    vector<char> v(unique.begin(), unique.end());

    for (auto it = v.begin(); it != v.end();) {
        int support = 0;
        for (auto& p : conditionalPattern) {
            if (find(p.first.begin(), p.first.end(), *it) != p.first.end())
                support += p.second;
        }
        if (support < min_support)
            it = v.erase(it);
        else
            ++it;
    }

  
    sort(v.begin(), v.end(), [&](char a, char b) {
        int sa = 0, sb = 0;
        for (auto& p : conditionalPattern) {
            if (find(p.first.begin(), p.first.end(), a) != p.first.end()) sa += p.second;
            if (find(p.first.begin(), p.first.end(), b) != p.first.end()) sb += p.second;
        }
        if (sa == sb) return a < b;
        return sa > sb;
        });

    
    return v;
}
void frequentItem1(int min_support) {
    set<char> unique;
    for (auto &it : Transactions) {
        for (char item : it.second) {
            unique.insert(item);
        }
    }
    vector <char > v(unique.begin(), unique.end());
    vector<char> update = Update_Transaction(v, min_support);
    for (int i = 0;i < update.size();i++) {
        frequentItemsets[{update[i]}] = calc_support({ update[i] });

    }

}
void frequentPattern_2orMore(int min_support) {
    for (auto& it : All_Nodes) {
        char item = it.first;
        map<vector<char>, int> patternBase;
        ConditionalPatternBase(item, patternBase);
        if (patternBase.empty()) {
           
            continue;
        }
        vector<char> condItems = unique_itemset(item, min_support);
        int totalSupport = calc_support({ item });
      
        if (totalSupport >= min_support) {
            for (auto& p : patternBase) {
                vector<char> pattern = p.first;
                pattern.push_back(item);
                sort(pattern.begin(),pattern.end());

                if (pattern.size() >= 2) {
                    int support = calc_support(pattern);  
                    if (support >= min_support)           
                        frequentItemsets[pattern] = support;
                }
            }
        }
        else {
            cout << "  Item " << item << " not frequent it less than min_support\n";
        }
    }

  
}
int main()
{


    Transactions = {
       {1, {'M', 'O', 'N', 'K', 'E', 'Y'}},
       {2, {'D', 'O', 'N', 'K', 'E', 'Y'}},
       {3, {'M', 'A', 'K', 'E'}},
       {4, {'M', 'U', 'C', 'K', 'Y'}},
       {5, {'C', 'O', 'O', 'K', 'I', 'E'}}
    };
    cout << "\n                ==================== 🎀 Welcome to FpGrowth Algorithm 🎀 ====================\n";
    float actual_min_support;
    cout << "please enter the minimum support .... % : ";cin >> actual_min_support ;
    int min_support = (actual_min_support / 100) * 5;
    cout << endl;
    float min_confidence;
    cout << "please enter the minimum confidence .... % : ";cin >> min_confidence;

    BuildFpTree(min_support);
    frequentItem1(min_support);
    frequentPattern_2orMore(min_support);
    cout << "\n                ====================  ALL Frequent ItemSet  ====================\n";
    for (auto freq : frequentItemsets) {
        cout << " { ";
        for (char c : freq.first) cout << c << " ";
        cout << " } ";
        cout << " sup -> " << freq.second << "\n";
    }
    cout << "\n                ====================  Strong association rules ====================\n";
    //display all frequent itemset that has cof >= min_conf in a beautiful way
    cout << "\n                ====================  Dependence   ====================\n";
    //display all frequent itemset with the lift and write the type of this association
    cout << "\n                ==================== 🎀 Thanks for your time 🎀 ====================\n";
}




//vector <char> unique_itemset(int min_support) {
//    set<char> unique;  
//    map<int, vector<char>> t = Transactions;
//    for (auto it = t.begin(); it != t.end(); ++it) {
//        for (char item : it->second) {
//            unique.insert(item); 
//        }
//    }
//    vector <char > v(unique.begin(), unique.end());
//    return Update_Transaction(v, min_support);
//}



//void ConditionalPatternBase(char item, map<vector<char>, int>& pattern) {
    //    for (node* n : All_Nodes[item]) {
    //        int support = n->sup_count; 
    //        vector<char> path;
    //        node* ParentNode = n->parent;
    //       //while not root
    //        while (ParentNode != NULL && ParentNode->item != '*') { 
    //            path.push_back(ParentNode->item);
    //            ParentNode = ParentNode->parent;
    //        }
    //
    //        if (!path.empty()) {
    //            reverse(path.begin(), path.end()); 
    //            pattern[path] += support;
    //        }
    //    }
    //}