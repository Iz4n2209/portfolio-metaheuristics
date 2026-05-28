#include <localsearch.h>
#include <random.hpp>
#include <vector>
#include <algorithm>

using namespace std;

template <typename tDomain>
vector<pair<int,int>> LocalSearch<tDomain>::generateNeighborhood(int N) {
    vector<pair<int, int>> neighborhood(N * (N - 1));
    int idx = 0;
    for (int p1 = 0; p1 < N; p1++)
        for (int p2 = 0; p2 < N; p2++)
            if (p1 != p2)
                neighborhood[idx++] = {p1, p2};
    
    return neighborhood;
}

template <typename tDomain>
ResultMH<tDomain> LocalSearch<tDomain>::optimize(Problem<tDomain>& problem, int maxevals) {
    tSolution<tDomain> initial = problem.createSolution();
    tFitness initial_fitness = problem.fitness(initial);
    ResultMH<tDomain> result = optimizeFrom(initial, initial_fitness, problem, maxevals - 1);
    return ResultMH<tDomain>(result.solution, result.fitness, result.evaluations + 1);
}

template <typename tDomain>
ResultMH<tDomain> LocalSearch<tDomain>::optimizeFrom(tSolution<tDomain>& initial, tFitness initial_fitness, Problem<tDomain>& problem, int maxevals) {
    int evals = 0;
    int N = problem.getSolutionSize();
    tSolution<tDomain> current = initial;
    tFitness current_fitness = initial_fitness;

    if (neighborhood.empty()) neighborhood = generateNeighborhood(N);

    pair<double, double> limits = problem.getSolutionDomainRange();
    bool improved = true;
    
    while (improved && evals < maxevals) {
        improved = false;
        Random::shuffle(neighborhood);

        for (size_t i = 0; i < neighborhood.size() && evals < maxevals && !improved; i++) {
            int p1 = neighborhood[i].first;
            int p2 = neighborhood[i].second;
 
            if (current[p1] <= limits.first) continue;
            double intended_transfer = this->RATIO * current[p1];
            double max_removable = min(intended_transfer, current[p1] - limits.first);
            double amount_to_transfer = min(max_removable, limits.second - current[p2]);
            if ((current[p2] < limits.first && amount_to_transfer < limits.first - current[p2]) || amount_to_transfer <= 0.0) continue;
 
            tSolution<tDomain> neighbor = current;
            neighbor[p1] -= amount_to_transfer;
            neighbor[p2] += amount_to_transfer;
 
            evals++;
            tFitness neighbor_fitness = problem.fitness(neighbor);
            if (neighbor_fitness > current_fitness) {
                current = neighbor;
                current_fitness = neighbor_fitness;
                improved = true;
            }
        }
    }

    return ResultMH<tDomain>(current, current_fitness, evals);
}

template class LocalSearch<double>;
