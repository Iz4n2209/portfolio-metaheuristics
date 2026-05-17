#include "age.h"
#include <limits>

AGE::AGE(CrossType cross_type, int pop_size, double pm) : GeneticAlgorithm(cross_type, pop_size, 1.0, pm) {}

ResultMH<double> AGE::optimize(Problem<double>& problem, int max_evals) {
    vector<vector<double>> population;
    vector<double> population_fitnesses;
    unsigned int evals = 0;

    for (int i = 0; i < population_size; i++) {
        population.push_back(problem.createSolution());
        population_fitnesses.push_back(problem.fitness(population.back()));
        evals++;
    }

    int num_genes = population[0].size();

    int global_best_idx = bestIndex(population_fitnesses);
    vector<double> best_solution = population[global_best_idx];
    double best_fitness = population_fitnesses[global_best_idx];

    while (evals < max_evals) {
        int parent1 = tournament(population_fitnesses);
        int parent2 = tournament(population_fitnesses);
        pair<vector<double>, vector<double>> children(population[parent1], population[parent2]);
        
        switch (cross_type) {
            case CrossType::ARITHMETIC:
                children = crossArithmetic(population[parent1], population[parent2]);
                break;
            case CrossType::BLX:
                children = crossBLX(population[parent1], population[parent2]);
                break;
        }
        if (!problem.isValid(children.first)) problem.fix(children.first);
        if (!problem.isValid(children.second)) problem.fix(children.second);

        if (Random::get(0.0, 1.0) < pm) {
            mutate(children.first);
            if (!problem.isValid(children.first)) problem.fix(children.first);
        }
        if (Random::get(0.0, 1.0) < pm) {
            mutate(children.second);
            if (!problem.isValid(children.second)) problem.fix(children.second);
        }

        double f1 = problem.fitness(children.first);
        evals++;
        if (f1 > best_fitness) { 
            best_fitness = f1; 
            best_solution = children.first;
        }
        
        double f2 = numeric_limits<double>::lowest();
        if (evals < max_evals) {
            f2 = problem.fitness(children.second);
            evals++;
            if (f2 > best_fitness) { best_fitness = f2; best_solution = children.second; }
        }

        pair<vector<double>, double> best_child, worst_child;
        if (f1 > f2) {
            best_child = {children.first, f1};
            worst_child = {children.second, f2};
        } else {
            best_child = {children.second, f2};
            worst_child = {children.first, f1};
        }

        int worst_index = worstIndex(population_fitnesses);
        
        if (best_child.second > population_fitnesses[worst_index]) {
            population[worst_index] = best_child.first;
            population_fitnesses[worst_index] = best_child.second;
            
            worst_index = worstIndex(population_fitnesses);
        }
        
        if (worst_child.second > population_fitnesses[worst_index]) {
            population[worst_index] = worst_child.first;
            population_fitnesses[worst_index] = worst_child.second;
        }
    }
    
    return ResultMH<double>{best_solution, best_fitness, evals};
}