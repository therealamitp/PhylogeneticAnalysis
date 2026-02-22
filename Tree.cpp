//
//  Tree.cpp
//  7-25
//
//  Created by Amit Prakash on 7/30/25.
//
// Tree.cpp // 7-25 // // Created by Amit Prakash on 7/30/25. //
#include "Probability.hpp"
#include "Tree.hpp"
#include "Node.hpp"
#include "RandomVariable.hpp"
#include "Msg.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <fstream>
#include <string>

Tree::Tree(std::vector<std::string> TN, double lambda) {
    std::cout << "Enter constructor" << std::endl;
    RandomVariable& rng = RandomVariable::randomVariableInstance();

    std::vector<std::string> TaxonNames;
    for (size_t i = 0; i < TN.size(); i++) {
        TaxonNames.push_back(TN[i]);
    }

    Root = addNode();

    for (int i = 0; i < 3; i++) {
        Node* p = addNode();
        p->setisTip(true);
        p->setIndex(i);
        p->setName(TaxonNames[i]);
        p->addNeighbor(Root);
        p->setAncestor(Root);
    }

    for (size_t i = 3; i < TaxonNames.size(); i++) {
        Node* p = nullptr;
        do {
            double u = rng.uniformRv();
            int whichNode = (int)(u * Nodes.size());
            p = Nodes[whichNode];
        } while (p == Root);

        Node* panc = p->getAncestor();
        p->removeNeighbor(panc);

        Node* newTip = addNode();
        newTip->setIndex(i);
        newTip->setisTip(true);
        newTip->setName(TaxonNames[i]);

        Node* newint = addNode();
        p->addNeighbor(newint);
        p->setAncestor(newint);
        newint->addNeighbor(panc);
        newint->setAncestor(panc);
        newint->addNeighbor(newTip);
        newTip->setAncestor(newint);
    }

    initalizeDownPassSequence();

    int idx = 10;
    for (Node* p : DownPassSequence)
        if (!p->getisTip())
            p->setIndex(idx++);

    for (Node* p : DownPassSequence)
        if (p != Root)
            p->setbranchLength(Probability::Exponential::rv(&rng, lambda));
}

Tree::Tree(int nt, double lambda) : NumTaxa(nt) {
    std::cout << "Enter constructor" << std::endl;
    RandomVariable& rng = RandomVariable::randomVariableInstance();

    std::vector<std::string> TaxonNames;
    for (int i = 0; i < nt; i++) {
        TaxonNames.push_back("t" + std::to_string(i));
    }

    Root = addNode();

    for (int i = 0; i < 3; i++) {
        Node* p = addNode();
        p->setisTip(true);
        p->setIndex(i);
        p->setName(TaxonNames[i]);
        p->addNeighbor(Root);
        p->setAncestor(Root);
    }

    for (int i = 3; i < nt; i++) {
        Node* p = nullptr;
        do {
            double u = rng.uniformRv();
            int whichNode = (int)(u * Nodes.size());
            p = Nodes[whichNode];
        } while (p == Root);

        Node* panc = p->getAncestor();
        p->removeNeighbor(panc);

        Node* newTip = addNode();
        newTip->setIndex(i);
        newTip->setisTip(true);
        newTip->setName(TaxonNames[i]);

        Node* newint = addNode();
        p->addNeighbor(newint);
        p->setAncestor(newint);
        newint->addNeighbor(panc);
        newint->setAncestor(panc);
        newint->addNeighbor(newTip);
        newTip->setAncestor(newint);
    }

    initalizeDownPassSequence();

    int idx = nt;
    for (Node* p : DownPassSequence)
        if (!p->getisTip())
            p->setIndex(idx++);

    for (Node* p : DownPassSequence)
        if (p != Root)
            p->setbranchLength(Probability::Exponential::rv(&rng, lambda));
}

Tree::~Tree(void) { }

void Tree::initalizeDownPassSequence(void) {
    if (Root == nullptr)
        Msg::error("Root is Null Pointer");

    DownPassSequence.clear();
    PassDown(Root, Root);
}

void Tree::print(void) {
    ShowNode(Root, 0);
}

Node* Tree::addNode(void) {
    Node* NewNode = new Node;
    NewNode->setOffset((int)Nodes.size());
    Nodes.push_back(NewNode);
    return NewNode;
}

void Tree::PassDown(Node* p, Node* from) {
    if (p != nullptr) {
        std::set<Node*> pneighbors = p->getNeighbors();
        for (Node* d : pneighbors)
            if (d != from)
                PassDown(d, p);

        p->setAncestor(from);
        DownPassSequence.push_back(p);
    }
}

void Tree::ShowNode(Node* p, int indent) {
    if (p != nullptr) {
        std::set<Node*> pneighbors = p->getNeighbors();

        for (int i = 0; i < indent; i++)
            std::cout << " ";

        std::cout << p->getIndex() << " [" << p << "] ( ";

        for (Node* n : pneighbors) {
            if (n == p->getAncestor())
                std::cout << "a_";
            std::cout << n->getIndex() << " ";
        }

        std::cout << ") ";
        std::cout << p->getName() << " " << p->getisTip() << " ";
        std::cout << std::fixed << std::setprecision(6);

        if (p != Root)
            std::cout << p->getbranchLength() << " ";
        else
            std::cout << "--- ";

        if (p == Root)
            std::cout << "<- Root ";

        std::cout << std::endl;

        for (Node* n : pneighbors)
            if (n != p->getAncestor())
                ShowNode(n, indent + 3);
    }
}

void Tree::simBM(double a, double sig2){
    if (sig2 <= 0) {
        Msg::error("rate must be positive");
    }
    initalizeDownPassSequence();
    simdata.clear();
    RandomVariable& rng = RandomVariable::randomVariableInstance();
    for (auto i = DownPassSequence.rbegin(); i != DownPassSequence.rend(); i++){
        Node* n = *i;
        if (n == Root){
            simdata[n->getIndex()] = a;
        }
        else {
            Node* nanc = n->getAncestor();
            double ancval = simdata[nanc->getIndex()];
            double bl = n->getbranchLength();
            double sd = std::sqrt(sig2 * bl);
            double val = Probability::Normal::rv(&rng, ancval, sd);
            simdata[n->getIndex()] = val;
        }
    }
}

