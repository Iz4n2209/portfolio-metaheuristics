#include "ils.h"

ILS::ILS(int n_iters, double population_percentage) : MH<double>(), n_iters(n_iters), population_percentage(population_percentage) {}

vector<double> ILS::mutate(vector<double> s, Problem<double>& problem) {
    int m = problem.getSolutionSize();
    int n_mutations = population_percentage * m;

    vector<int> positions(m);
    iota(positions.begin(), positions.end(), 0);
    Random::shuffle(positions);
    positions.resize(n_mutations);

    vector<double> values(n_mutations);
    for (int i = 0; i < n_mutations; i++)
        values[i] = s[positions[i]];

    Random::shuffle(values);

    for (int i = 0; i < n_mutations; i++)
        s[positions[i]] = values[i];

    return s;
}

ResultMH<double> ILS::optimize(Problem<double>& problem, int maxevals) {
    unsigned int evals = 0;
    int evals_per_iter = maxevals / n_iters;

    vector<double> s = problem.createSolution();
    double fitness_s = problem.fitness(s);
    evals++;

    ResultMH<double> result = localSearch(s, fitness_s, problem, evals_per_iter - 1);
    evals += result.evaluations;

    vector<double> best_solution = result.solution;
    double best_fitness = result.fitness;

    for (int i = 1; i < n_iters; i++) {
        vector<double> mutated = mutate(best_solution, problem);
        double mutated_fitness = problem.fitness(mutated);
        evals++;

        ResultMH<double> local_result = localSearch(mutated, mutated_fitness, problem, evals_per_iter - 1);
        evals += local_result.evaluations;

        if (local_result.fitness > best_fitness) {
            best_solution = local_result.solution;
            best_fitness = local_result.fitness;
        }
    }

    return ResultMH<double>(best_solution, best_fitness, evals);
}