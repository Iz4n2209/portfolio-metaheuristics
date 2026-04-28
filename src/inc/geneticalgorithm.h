#pragma once
#include <vector>
#include <utility>
#include "mh.h"
#include "portfolioproblem.h"

using namespace std;

enum class CrossType {ARITHMETIC, BLX};

class GeneticAlgorithm : public MH<double> {
protected:
    CrossType crossover_type;
    int population_size;
    double pc;
    double pm;

    int tournament(const vector<double>& fitnesses, int k = 3);
    void mutate(vector<double>& individual);
    pair<vector<double>, vector<double>> crossArithmetic(const vector<double>& f1, const vector<double>& f2);
    pair<vector<double>, vector<double>> crossBLX(const vector<double>& f1, const vector<double>& f2, double alpha = 0.3);
    int bestIndex(const vector<double>& fitnesses);
    int worstIndex(const vector<double>& fitnesses);

public:
    GeneticAlgorithm(CrossType crossover, int pop_size, double pc, double pm);
};