//
//  Node.hpp
//  7-25
//
//  Created by Amit Prakash on 7/25/25.
//

#ifndef Node_hpp
#define Node_hpp
#include <set>
#include <string>
#include <vector>

class Node {
public:
    Node(void);
    void addNeighbor(Node* p);
    Node* getAncestor(void){return ancestor;}
    bool getisTip(void){return isTip;}
    double getbranchLength(void){return branchLength;}
    std::vector<Node*>& getDescendants(void);
    std::string getName(void){return name;}
    std::set<Node*>& getNeighbors(void){return neighbors;}
    int getOffset(void){return offset;}
    int getIndex(void){return index;}
    void setAncestor(Node* p){ancestor=p;}
    void setisTip(bool p){isTip=p;}
    void setbranchLength(double p){branchLength=p;}
    void setName(std::string p){name=p;}
    void setOffset(int p){offset=p;}
    void setIndex(int p){index=p;}
    void removeNeighbor(Node*p);
private:
    Node* ancestor;
    bool isTip;
    double branchLength;
    std::vector<Node*> descendants;
    std::string name;
    std::set<Node*> neighbors;
    int offset;
    int index;
};

#endif /* Node_hpp */

