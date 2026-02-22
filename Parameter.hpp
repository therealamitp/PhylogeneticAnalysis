#ifndef Parameter_hpp
#define Parameter_hpp
#include <string>
class Model;
class Parameter {
public:
    Parameter (void) = delete;
    Parameter (double prob, Model* M, std::string N);
    std::string getName (void) {return ParmName;}
    double GetProposalProbability (void) {return ProposalProbability;}
    virtual double lnProbability (void) = 0;
    virtual void print (void) = 0;
    void SetProposalProbability (double x) {ProposalProbability = x;}
    virtual double update (void) = 0;
    virtual void UpdateForAcceptance (void) = 0;
    virtual void UpdateForRejection (void) = 0;
protected:
    Model* model;
    std::string ParmName;
    double ProposalProbability;
    
};


#endif /* Parameter_hpp */
