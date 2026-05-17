#include "am.h"

AM::AM(CrossType crossover, int pop_size, double pc, double pm, AMType type) : AGG(crossover, pop_size, pc, pm), ls(0.15), type(type) {}

ResultMH<double> AM::optimize(Problem<double>& problem, int max_evals) {
    vector<vector<double>> population;
    vector<double> population_fitnesses;
    unsigned int evals = 0;

    for (int i = 0; i < population_size; i++) {
        population.push_back(problem.createSolution());
        population_fitnesses.push_back(problem.fitness(population.back()));
        evals++;
    }

    int expected_cross = pc * population_size / 2;
    int num_mutations = pm * population_size;

    int global_best_idx = bestIndex(population_fitnesses);
    vector<double> best_solution = population[global_best_idx];
    double best_fitness = population_fitnesses[global_best_idx];

    int num_generations = 0;
    while (evals < max_evals) { 
        num_generations++;

        vector<vector<double>> next_population;
        vector<double> next_population_fitnesses(population_size, 0.0);
        vector<bool> needs_eval(population_size, false);
        int num_cross = expected_cross;

        for (int i = 0; i < population_size / 2; i++) {
            int parent1 = tournament(population_fitnesses);
            int parent2 = tournament(population_fitnesses);
            pair<vector<double>, vector<double>> children(population[parent1], population[parent2]);

            if (num_cross > 0) {
                children = crossBLX(population[parent1], population[parent2]);

                if (!problem.isValid(children.first)) problem.fix(children.first);
                if (!problem.isValid(children.second)) problem.fix(children.second);

                needs_eval[i*2] = true;
                needs_eval[i*2+1] = true;
                num_cross--;
            } else {
                next_population_fitnesses[i*2] = population_fitnesses[parent1];
                next_population_fitnesses[i*2+1] = population_fitnesses[parent2];
            }

            next_population.push_back(children.first);
            next_population.push_back(children.second);
        }

        for (int i = 0; i < num_mutations; i++) {
            int mutant_index = Random::get(0, population_size - 1);
            mutate(next_population[mutant_index]);

            if (!problem.isValid(next_population[mutant_index])) problem.fix(next_population[mutant_index]);

            needs_eval[mutant_index] = true;
        }

        bool budget_exhausted_mid_loop = false;
        for (int i = 0; i < population_size; i++) {
            if (needs_eval[i]) {
                if (evals >= max_evals) { 
                    budget_exhausted_mid_loop = true; 
                    break; 
                }
                next_population_fitnesses[i] = problem.fitness(next_population[i]);
                evals++;

                if (next_population_fitnesses[i] > best_fitness) {
                    best_fitness = next_population_fitnesses[i];
                    best_solution = next_population[i];
                }
            }
        }

        if (!budget_exhausted_mid_loop) {
            int best_parent_index = bestIndex(population_fitnesses);
            int best_child_index = bestIndex(next_population_fitnesses);
            
            if (next_population_fitnesses[best_child_index] < population_fitnesses[best_parent_index]) {
                int worst_child_index = worstIndex(next_population_fitnesses);
                
                next_population[worst_child_index] = population[best_parent_index];
                next_population_fitnesses[worst_child_index] = population_fitnesses[best_parent_index];
            }
        }

        population = next_population;
        population_fitnesses = next_population_fitnesses;
        
        if (num_generations % 10 == 0) {
            switch (type) {
                case AMType::ALL:
                    for (int i = 0; i < population_size; i++) {
                        if (evals >= max_evals) break;
                        applyLS(i, problem, max_evals, evals, population, population_fitnesses, best_solution, best_fitness);
                    }
                    break;

                case AMType::RAND:
                    for (int i = 0; i < population_size; i++) {
                        if (evals >= max_evals) break;
                        if (Random::get(0.0, 1.0) < 0.1)
                            applyLS(i, problem, max_evals, evals, population, population_fitnesses, best_solution, best_fitness);
                    }
                    break;

                case AMType::BEST:
                    vector<int> indices(population_size);
                    iota(indices.begin(), indices.end(), 0);
                    sort(indices.begin(), indices.end(), [&](int a, int b) {
                        return population_fitnesses[a] > population_fitnesses[b];
                    });
                    int num_best = 0.1 * population_size;
                    for (int i = 0; i < num_best; i++) {
                        if (evals >= max_evals) break;
                        applyLS(indices[i], problem, max_evals, evals, population, population_fitnesses, best_solution, best_fitness);
                    }
                    break;
            }
        }
    }

    return ResultMH<double>{best_solution, best_fitness, evals};
}

void AM::applyLS(int idx, Problem<double>& problem, int max_evals, unsigned int& evals, vector<vector<double>>& population, vector<double>& population_fitnesses, vector<double>& best_solution, double& best_fitness) {
    int ls_evals = min(100, (int)(max_evals - evals));
    if (ls_evals <= 0) return;

    ResultMH<double> result = ls.optimizeFrom(population[idx], population_fitnesses[idx], problem, ls_evals);
    population[idx] = result.solution;
    population_fitnesses[idx] = result.fitness;
    evals += result.evaluations;

    if (population_fitnesses[idx] > best_fitness) {
        best_fitness = population_fitnesses[idx];
        best_solution = population[idx];
    }
}