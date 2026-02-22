#include "MCMC.hpp"
#include "Msg.hpp"
#include "RandomVariable.hpp"
#include "Model.hpp"
#include <iostream>
#include "WriteTSV.hpp"
//MCMC (int ng, int pf, int sf, Model* m);
//void run (void);
//void sample (int n, double lnl);
//int numcycles;
//int PrintFrequency;
//int SampleFrequency;
//Model* model;
MCMC::MCMC(int ng, int pf, int sf, Model* m, std::string outf): numcycles(ng), PrintFrequency(pf), SampleFrequency(sf), model(m), outfile(outf){
    
}
void MCMC::run(void){
    if (model != nullptr){
        double currlnl = model->lnlikelihood();
        double currlnp = model->lnpriorprobability();
        RandomVariable& rng = RandomVariable::randomVariableInstance();
        for (int n = 1; n <= numcycles; n++){
            double lnproposalratio = model->update();
            double newlnl = model->lnlikelihood();
            double lnlikelihoodratio = newlnl - currlnl;
            double newlnp = model->lnpriorprobability();
            double lnpriorratio = newlnp - currlnp;
            double lnr = lnlikelihoodratio + lnpriorratio + lnproposalratio;
            bool acceptmove = false;
            if (log(rng.uniformRv())<lnr) {
                acceptmove = true;
            }
            if (n% PrintFrequency == 0){
                std::cout<<n<<" -- "<<currlnl<<" -> "<<newlnl<< "\n";
//                model->print();
            }
            
            
            if (acceptmove == true){
                currlnl = newlnl;
                currlnp = newlnp;
                model-> updateforacceptance();
            }
            else {
                model-> updateforrejection();
            }
            if (n == 1 || n == numcycles || n% SampleFrequency == 0) {
                sample(n, currlnl);
            }
            
        }
    }
    else {
        Msg::error("Model not found");
    }
}
void MCMC::sample(int n, double lnl) {
    WriteTSV w = WriteTSV();
    if (n == 1){
        w.addFilepath(outfile, true);
        std::vector<std::string> cn = {"n", "lnL"};
        std::vector<std::string> headstring = model->GetParameterNames ();
        cn.insert(cn.end(), headstring.begin(), headstring.end());
        w.addColumnNamesTSV(cn);
    }
    else {
        w.addFilepath(outfile, false);
    }
    std::vector <double> dat = {(double) n, lnl};
    std::vector <double> parmstring = model -> GetParameterString();
    dat.insert(dat.end(), parmstring.begin(), parmstring.end());
    w.appendDataTSV(dat);
    if (n == numcycles){
        w.closeTSV();
    }
}
