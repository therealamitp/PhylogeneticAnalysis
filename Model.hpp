

#ifndef Model_hpp
#define Model_hpp
#include <vector>

class Parameter;

class Model{
public:
    //constructor
    Model (void);
    //destructor (free allocated memory)
    ~Model (void);
    virtual double lnlikelihood (void)=0;
    virtual double lnpriorprobability (void)=0;
    virtual double update (void)=0;
    virtual void updateforacceptance (void)=0;
    virtual void updateforrejection (void)=0;
    virtual void print (void)=0;
    virtual std::vector <std::string> GetParameterNames (void)=0;
    virtual std::vector <double> GetParameterString (void)=0;
    std::vector<Parameter*> parameters;
    Parameter* updatedparameter;
    // to do:
 // get parameter names returns vector of parameter names
// get parameter string returns vector of doubles containing the value in getValue

    
};

#endif /* Model_hpp */
