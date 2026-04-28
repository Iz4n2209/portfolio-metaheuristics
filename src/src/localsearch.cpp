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
    return optimizeFrom(initial, initial_fitness, problem, maxevals - 1); // -1 por la evaluación inicial
}

template <typename tDomain>
ResultMH<tDomain> LocalSearch<tDomain>::optimizeFrom(tSolution<tDomain>& initial, tFitness initial_fitness, Problem<tDomain>& problem, int maxevals) {
    int evals = 0;
    int N = problem.getSolutionSize();

    tSolution<tDomain> current = initial;
    tFitness current_fitness = initial_fitness;
    //evals++;

    vector<pair<int, int>> neighbors = generateNeighborhood(N);

    bool improved = true;
    while (improved && evals < maxevals) {
        improved = false;
        Random::shuffle(neighbors);

        for (size_t i = 0; i < neighbors.size() && evals < maxevals && !improved; i++) {
            evals++;
            int p1 = neighbors[i].first;
            int p2 = neighbors[i].second;
            
            pair<double, double> limits = problem.getSolutionDomainRange();

            tSolution<tDomain> neighbor = current;
            if (neighbor[p1] <= limits.first) continue;
            double intended_transfer = this->RATIO * neighbor[p1];
            double max_removable = min(intended_transfer, neighbor[p1] - limits.first);
            double amount_to_transfer = min(max_removable, limits.second - neighbor[p2]);
            if ((neighbor[p2] < limits.first && amount_to_transfer < limits.first) || amount_to_transfer <= 0.0) continue;
            neighbor[p1] -= amount_to_transfer;
            neighbor[p2] += amount_to_transfer;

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
