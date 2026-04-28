#ifndef PORTFOLIOPROBLEM_H
#define PORTFOLIOPROBLEM_H

#include "../common/problem.h"

using namespace std;

class PortfolioProblem : public Problem<double> {
private:
    int N_companies;
    int T_days; 
    double lo;
    double hi;
    
    vector<double> companies_base_profits;
    vector<vector<double>> companies_covariances_matrix;
    vector<double> companies_heuristics;

    const double LAMBDA = 500.0;
    const double TOLERANCE = 1e-8;

    vector<vector<double>> readCSV(string filename);
    void normalize(vector<double> &solution, double sum=-1.0);
    double getSolutionSum(const vector<double> &solution);
    vector<double> means(const vector<vector<double>> &data);
    vector<vector<double>> covarianceMatrix(const vector<vector<double>> &data);
    vector<double> baseProfits(const vector<vector<double>> &data);
    vector<double> calculateHeuristics();

public:
    PortfolioProblem(string filename, double min_w, double max_w);
    
    double getProfit(const vector<double> &solution);
    vector<double> getHeuristics();
    vector<double> createSolution() override;
    size_t getSolutionSize() override;
    pair<double, double> getSolutionDomainRange() override;
    tFitness fitness(const vector<double> &solution) override;
    bool isValid(const vector<double> &solution) override;
    void fix(vector<double> &solution) override;
};

#endif