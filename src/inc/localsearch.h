#pragma once
#include <mh.h>
#include <vector>

using namespace std;

template <typename tDomain>
class LocalSearch : public MH<tDomain> {
private:
    const double RATIO;
    vector<pair<int,int>> neighborhood;
    vector<pair<int,int>> generateNeighborhood(int N);

public:
    LocalSearch(double ratio = 0.4) : MH<tDomain>(), RATIO(ratio) {}
    virtual ~LocalSearch() {}
    virtual ResultMH<tDomain> optimize(Problem<tDomain>& problem, int maxevals) override; // genera solución aleatoria
    virtual ResultMH<tDomain> optimizeFrom(tSolution<tDomain>& initial, tFitness initial_fitness, Problem<tDomain>& problem, int maxevals); // parte de solución dada
};
