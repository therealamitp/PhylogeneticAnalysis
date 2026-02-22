#ifndef ParameterDouble_hpp
#define ParameterDouble_hpp
#include "Parameter.hpp"
#include <vector>
class ParameterDouble: public Parameter {
public:
    ParameterDouble (void) = delete;
    ParameterDouble (double prob, Model* M, std::string n, double min, double max);
    double getValue (void) {return value[0];} //0 is the one we update, 1 is the one we don't.
    double lnProbability (void);
    void print (void);
    double update (void);
    void UpdateForAcceptance (void);
    void UpdateForRejection (void);
private:
    double lowerbound;
    double upperbound;
    std::vector <double> value;
};

#endif /* ParameterDouble_hpp */
