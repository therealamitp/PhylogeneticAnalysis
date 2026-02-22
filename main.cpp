//
//  main.cpp
//  7-25
//
//  Created by Amit Prakash on 7/25/25.
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>
#include "TinyAI.hpp"
#include "CoinFlipModel.hpp"
#include "MCMC.hpp"
#include "RandomVariable.hpp"

//extract bias from one column of TSV (GPT)
static std::vector<double> readBiasSamplesFromTSV(const std::string& filepath) {
    std::ifstream in(filepath);
    std::vector<double> samples;

    if (!in.is_open()) {
        std::cerr << "Could not open TSV file: " << filepath << "\n";
        return samples;
    }

    std::string line;

    // Skip header
    if (!std::getline(in, line)) {
        return samples;
    }

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cell;
        std::vector<std::string> cols;

        while (std::getline(ss, cell, '\t')) {
            cols.push_back(cell);
        }

        if (cols.size() < 3) continue;

        try {
            samples.push_back(std::stod(cols[2]));
        } catch (...) {
        }
    }

    return samples;
}

// Computes the 95% credible interval
static std::pair<double, double> credibleInterval95(std::vector<double> samples) {
    if (samples.size() < 20) {
        return {0.0, 1.0};
    }

    std::vector<double> post(samples.begin(), samples.end());
    std::sort(post.begin(), post.end());

    size_t n = post.size();
    size_t i025 = static_cast<size_t>(std::floor(0.025 * (n - 1)));
    size_t i975 = static_cast<size_t>(std::floor(0.975 * (n - 1)));

    return {post[i025], post[i975]};
}

int main() {
    RandomVariable& rng = RandomVariable::randomVariableInstance();
    
    TinyAI ai;
    ai.init(42);
    ai.trainSynthetic(1500, 64, 0.05); // optional: comment out if you want even faster startup


    const int replicates = 100;
    const int flipsPerRep = 100;

    const int numcycles = 200000;
    const int printFreq = 10000;
    const int sampleFreq = 100;

    const std::string basePath = "/Users/amitprakash/Desktop/SIR/SIR Main/7-25/";
    const std::string outfile = basePath + "out.tsv";

    int hitCount = 0;

    for (int rep = 0; rep < replicates; rep++) {
        
        double theta_true = rng.uniformRv();
        
        
        int numHeads = 0;
        int numTails = 0;
        for (int i = 0; i < flipsPerRep; i++) {
            if (rng.uniformRv() < theta_true) numHeads++;
            else numTails++;
        }
        
        double theta_ai = ai.predict(numHeads, numTails);
        
        //run MCMC
        CoinFlipModel model(numHeads, numTails);
        
        
        MCMC mcmc(numcycles, printFreq, sampleFreq, &model, outfile);
        mcmc.run();
        
        
        std::vector<double> biasSamples = readBiasSamplesFromTSV(outfile);
        
        
        auto ci = credibleInterval95(biasSamples);
        double lower = ci.first;
        double upper = ci.second;
        
        
        bool hit = (lower <= theta_true && theta_true <= upper);
        if (hit) hitCount++;
        
        std::cout
        << "rep=" << rep
        << " true bias=" << theta_true
        << " heads=" << numHeads
        << " tails=" << numTails
        << " NeuralNetPrediction=" << theta_ai
        << " CredInt95%=[" << lower << ", " << upper << "]"
        << " predicted true bias within CI? " << (hit ? "yes" : "no")
        << "\n";
    }

    std::cout << "\nHits: " << hitCount << " / " << replicates << "\n";
    std::cout << "Estimated coverage: " << (double)hitCount / (double)replicates << "\n";

    return 0;
}
