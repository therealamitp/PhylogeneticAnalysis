//
//  Node.cpp
//  7-25
//
//  Created by Amit Prakash on 7/25/25.
//

#include "Node.hpp"



Node::Node(void):ancestor(nullptr), index(0), isTip(false), name(""){
}
void Node::addNeighbor(Node* p){
    neighbors.insert(p);
    bool found=false;
    for(Node* n: p->getNeighbors())
        if(n==this)
            found=true;
    if(found==false)
        p->addNeighbor(this);
}
std::vector<Node*>& Node:: getDescendants(void){
    descendants.clear();
    for(Node* n: neighbors)
        if(n!=ancestor)
            descendants.push_back(n);
    return descendants;
        
}
void Node::removeNeighbor(Node* p){
    neighbors.erase(p);
    bool found=false;
    for(Node* n: p->getNeighbors())
        if(n==this)
            found=true;
    if(found==true)
        p->removeNeighbor(this);
    
}

