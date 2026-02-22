#ifndef MCMC_hpp
#define MCMC_hpp
#include <string>
class Model;


class MCMC {
public:
    MCMC (void) = delete;
    MCMC (int ng, int pf, int sf, Model* m, std::string outf);
    void run (void);
private:
    void sample (int n, double lnl);
    int numcycles;
    int PrintFrequency;
    int SampleFrequency;
    std::string outfile;
    Model* model;
};

#endif /* MCMC_hpp */
