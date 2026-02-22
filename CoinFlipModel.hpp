#ifndef CoinFlipModel_hpp
#define CoinFlipModel_hpp
#include "Model.hpp"
class ParameterDouble;
class Parameter;
class CoinFlipModel: public Model {
public:
    CoinFlipModel (int numheads, int numtails);
    double lnlikelihood (void);
    double lnpriorprobability (void);
    double update (void);
    void updateforacceptance (void);
    void updateforrejection (void);
    void print (void);
    std::vector <std::string> GetParameterNames (void);
    std::vector <double> GetParameterString (void);
private:
    int numberheads;
    int numbertails;
    ParameterDouble* bias;
    Parameter* UpdatedParameter;
    
};

#endif /* CoinFlipModel_hpp */
