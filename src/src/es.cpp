#include "es.h"

ES::ES(double fi, double mu) : MH<double>(), fi(fi), mu(mu) {}

ResultMH<double> ES::optimize(Problem<double> &problem, int maxevals) {
    vector<double> s = problem.createSolution();
    double fitness_s = problem.fitness(s);
    return optimizeFrom(s, fitness_s, problem, maxevals - 1);
}

ResultMH<double> ES::optimizeFrom(vector<double>& s, double fitness_s, Problem<double> &problem, int maxevals) {
    unsigned int evals = 0;
    int m = problem.getSolutionSize();

    vector<double> best_solution = s;
    double best_fitness = fitness_s;

    double T = mu * abs(fitness_s) / -log(fi);
    if (T_f >= T) T_f = T * 1e-3;

    int max_neighbors = 10 * m;
    int max_successes = m;

    double M = (double)maxevals / max_neighbors;
    double beta = (T - T_f) / (M * T * T_f);

    pair<double, double> limits = problem.getSolutionDomainRange();

    do {
        int n_successes = 0;
        int n_neighbors = 0;

        while (n_neighbors < max_neighbors && n_successes < max_successes && evals < (unsigned)maxevals) {
            vector<double> prime_s = s;
            int pos_change = Random::get(0, m - 1);
            prime_s[pos_change] = Random::get(limits.first, limits.second);

            double fitness_prime_s = problem.fitness(prime_s);
            double delta_f = fitness_s - fitness_prime_s;
            evals++;
            n_neighbors++;

            if (delta_f < 0.0 || Random::get(0.0, 1.0) < exp(-delta_f / T)) {
                s = prime_s;
                fitness_s = fitness_prime_s;
                n_successes++;

                if (fitness_s > best_fitness) {
                    best_solution = s;
                    best_fitness = fitness_s;
                }
            }
        }

        T = T / (1.0 + beta * T);

        if (n_successes == 0) break;

    } while (evals < (unsigned)maxevals);

    return ResultMH<double>(best_solution, best_fitness, evals);
}