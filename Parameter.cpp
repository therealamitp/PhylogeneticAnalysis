#include "Parameter.hpp"


Parameter::Parameter(double prob, Model* M, std::string n): ProposalProbability(prob), model(M), ParmName(n) {
    
}
