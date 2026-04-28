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

    int num_generations = 0;
    while (evals < max_evals) {
        num_generations++;

        vector<vector<double>> next_population;
        int num_cross = expected_cross;

        for (int i = 0; i < population_size / 2; i++) {
            int parent1 = tournament(population_fitnesses);
            int parent2 = tournament(population_fitnesses);
            pair<vector<double>, vector<double>> children(population[parent1], population[parent2]);
            
            if (num_cross > 0) {
                children = crossBLX(population[parent1], population[parent2]);

                if (!problem.isValid(children.first)) problem.fix(children.first);
                if (!problem.isValid(children.second)) problem.fix(children.second);

                num_cross--;
            }

            next_population.push_back(children.first);
            next_population.push_back(children.second);
        }
        
        for (int i = 0; i < num_mutations; i++) {
            int mutant_index = Random::get(0, population_size - 1);
            mutate(next_population[mutant_index]); 
            
            if (!problem.isValid(next_population[mutant_index])) problem.fix(next_population[mutant_index]);
        }

        vector<double> next_population_fitnesses;
        for (int i = 0; i < population_size; i++) {
            next_population_fitnesses.push_back(problem.fitness(next_population[i]));
            evals++;
        }

        int best_parent_index = bestIndex(population_fitnesses);
        int best_child_index = bestIndex(next_population_fitnesses);
        
        if (next_population_fitnesses[best_child_index] < population_fitnesses[best_parent_index]) {
            int worst_child_index = worstIndex(next_population_fitnesses);
            
            next_population[worst_child_index] = population[best_parent_index];
            next_population_fitnesses[worst_child_index] = population_fitnesses[best_parent_index];
        }
        
        population = next_population;
        population_fitnesses = next_population_fitnesses;
        
        if (num_generations % 10 == 0) {
            switch (type)
            {
                case AMType::ALL:
                {
                    for (int i = 0; i < population_size; i++) {
                        int ls_evals = min(100, (int)(max_evals - evals));
                        if (ls_evals <= 0) break;
                        
                        ResultMH<double> ls_result = ls.optimizeFrom(population[i], population_fitnesses[i], problem, ls_evals);
                        population[i] = ls_result.solution;
                        population_fitnesses[i] = ls_result.fitness;
                        evals += ls_result.evaluations;
                    }
                    break;
                }
                case AMType::RAND:
                {
                    double pls = 0.1;
                    for (int i = 0; i < population_size; i++) {
                        if (Random::get(0.0, 1.0) < pls) {
                            int ls_evals = min(100, (int)(max_evals - evals));
                            if (ls_evals <= 0) break;
                            
                            ResultMH<double> ls_result = ls.optimizeFrom(population[i], population_fitnesses[i], problem, ls_evals);
                            population[i] = ls_result.solution;
                            population_fitnesses[i] = ls_result.fitness;
                            evals += ls_result.evaluations;
                        }
                    }
                    
                    break;
                }
                case AMType::BEST:
                {
                    double portion = 0.1;
                    vector<int> indices(population_size);
                    iota(indices.begin(), indices.end(), 0);
                    
                    sort(indices.begin(), indices.end(), [&](int a, int b) {
                        return population_fitnesses[a] > population_fitnesses[b];
                    });

                    int num_best = portion * population_size;
                    for (int i = 0; i < num_best; i++) {
                        int idx = indices[i];
                        int ls_evals = min(100, (int)(max_evals - evals));
                        if (ls_evals <= 0) break;

                        ResultMH<double> ls_result = ls.optimizeFrom(population[idx], population_fitnesses[idx], problem, ls_evals);
                        population[idx] = ls_result.solution;
                        population_fitnesses[idx] = ls_result.fitness;
                        evals += ls_result.evaluations;

                    }
                    break;
                }
            }
        }
    }
    
    int absolute_best = bestIndex(population_fitnesses);
    return ResultMH<double>{population[absolute_best], population_fitnesses[absolute_best], evals};
}