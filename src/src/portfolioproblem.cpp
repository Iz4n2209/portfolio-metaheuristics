#include "../inc/portfolioproblem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>

using namespace std;

vector<vector<double>> PortfolioProblem::readCSV(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error al abrir el archivo: " << filename << endl;
        exit(1);
    }

    string line;
    vector<vector<double>> data;

    getline(file, line);
    
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string value;
        vector<double> row;
        
        getline(ss, value, ',');
        
        while (getline(ss, value, ',')) {
            try {
                row.push_back(stod(value));
            } catch (const invalid_argument &e) {
                cerr << "Valor inválido: " << value << endl;
                exit(1);
            }
        }

        if (!row.empty())
            data.push_back(row);
    } 
    file.close();
    
    return data;
}

double PortfolioProblem::getSolutionSum(const vector<double> &solution) {
    double sum = 0.0;
    for (double w : solution) sum += w;
    return sum;
}

void PortfolioProblem::normalize(vector<double> &solution, double sum) {
    if (sum <= -1.0) sum = getSolutionSum(solution);
    for (double &w : solution) w /= sum;
}

vector<double> PortfolioProblem::means(const vector<vector<double>> &data) {
    vector<double> means(N_companies, 0.0);
    for(int i = 0; i < N_companies; i++) {
        for(int t = 0; t < T_days; t++) {
            means[i] += data[t][i];
        }
        means[i] /= T_days;
    }
    
    return means;
}

vector<vector<double>> PortfolioProblem::covarianceMatrix(const vector<vector<double>> &data) {
    vector<vector<double>> covariances_matrix(N_companies, vector<double>(N_companies, 0.0)); 
    vector<double> companies_means = means(data);
    for (int i = 0; i < N_companies; i++) {
        for (int j = 0; j < N_companies; j++) {
            double acum = 0.0;
            for (int t = 0; t < T_days; t++) {
                acum += (data[t][i] - companies_means[i]) * (data[t][j] - companies_means[j]);
            }
            covariances_matrix[i][j] = acum / T_days;
        }
    }
    return covariances_matrix;
}

vector<double> PortfolioProblem::baseProfits(const vector<vector<double>> &data) {
    vector<double> base_profits(N_companies, 0.0);
    for (int i = 0; i < N_companies; i++) {
        double sum = 0.0;
        for (int t = 0; t < T_days; t++)
            sum += log(1.0 + data[t][i]);
        base_profits[i] = sum;
    }
    return base_profits;
}

PortfolioProblem::PortfolioProblem(string filename, double min_w, double max_w) {
    lo = min_w;
    hi = max_w;
    vector<vector<double>> raw_data = readCSV(filename);
    T_days = raw_data.size();
    N_companies = raw_data[0].size();

    companies_covariances_matrix = covarianceMatrix(raw_data);
    companies_base_profits = baseProfits(raw_data);
    companies_heuristics = calculateHeuristics();
}

size_t PortfolioProblem::getSolutionSize() {
    return N_companies;
}

pair<double, double> PortfolioProblem::getSolutionDomainRange() {
    return make_pair(lo, hi);
}

vector<double> PortfolioProblem::createSolution() {
    double sum = 0.0;
    int num_zeros = Random::get(1, N_companies - 1);
    vector<double> solution(N_companies, 0.0);
    for (int i = 0; i < N_companies - num_zeros; i++) {
        solution[i] = Random::get(lo, hi);
        sum += solution[i];
    }

    if (abs(1.0 - sum) > TOLERANCE) normalize(solution, sum);
    
    Random::shuffle(solution);
    
    if (!isValid(solution)) fix(solution);
    
    return solution;
}

vector<double> PortfolioProblem::calculateHeuristics() {
    vector<double> heuristics(N_companies, 0.0);
    
    for (int i = 0; i < N_companies; i++) {
        double sum = 0.0;
        for(int j = 0; j < N_companies; j++)
            sum += companies_covariances_matrix[i][j];
        heuristics[i] = companies_base_profits[i] - LAMBDA * sum / N_companies;
    }
    
    return heuristics;
}

vector<double> PortfolioProblem::getHeuristics() {
    return companies_heuristics;
}

void PortfolioProblem::fix(vector<double> &solution) {
    for (double &w : solution) {
        if (w < lo - TOLERANCE) w = 0.0;
        else if (w > hi + TOLERANCE) w = hi;
    }

    double diff = 1.0 - getSolutionSum(solution);
    while (abs(diff) > TOLERANCE) {
        if (diff > TOLERANCE) {
            vector<int> available;
            for (int i = 0; i < N_companies; i++)
                if (solution[i] > 0.0 && solution[i] < hi - TOLERANCE)
                    available.push_back(i);
            
            if (available.empty()) {
                vector<int> zeros;
                for (int i = 0; i < N_companies; i++)
                    if (solution[i] <= 0.0) 
                        zeros.push_back(i);
                
                if (!zeros.empty()) {
                    int random_zero_index = zeros[Random::get(0, (int)zeros.size() - 1)];
                    double add = min(hi, max(lo, diff));
                    solution[random_zero_index] = add;
                    diff -= add;
                } else break;
            } else {
                double share = diff / available.size();
                for (int idx : available) {
                    double add = min(hi - solution[idx], share);
                    solution[idx] += add;
                    diff -=add; 
                }
            }
        } else if (diff < -TOLERANCE) {
            vector<int> available;
            for (int i = 0; i < N_companies; i++) {
                if (solution[i] > lo + TOLERANCE)
                    available.push_back(i);
            }

            if (available.empty()) {
                for (int i = 0; i < N_companies; i++) {
                    if (solution[i] > 0.0) {
                        double sub = solution[i];
                        solution[i] -= sub;
                        diff += sub;
                        break;
                    }
                }
            } else {
                double share = (-diff) / available.size();
                for (int idx : available) {
                    double sub = min(solution[idx] - lo, share);
                    solution[idx] -= sub;
                    diff += sub;
                }
            }
        }
    }
}

bool PortfolioProblem::isValid(const vector<double> &solution) {
    bool result = true;
    double sum = 0.0;
    for (double w : solution) {
        if (w > TOLERANCE && (w < lo - TOLERANCE || w > hi + TOLERANCE)) result = false;
        sum += w;
    }
    if (abs(1.0 - sum) > TOLERANCE) result = false;

    return result;
}

tFitness PortfolioProblem::fitness(const vector<double> &solution) {
    double profit = 0.0;
    double risk = 0.0;

    for (int i = 0; i < N_companies; i++)
        if (solution[i] > TOLERANCE)
            profit += solution[i] * companies_base_profits[i];

    for (int i = 0; i < N_companies; i++) {
        if (solution[i] > TOLERANCE) {
            risk += solution[i] * solution[i] * companies_covariances_matrix[i][i];
            for(int j = i + 1; j < N_companies; j++) {
                if(solution[j] > TOLERANCE)
                    risk += 2.0 * solution[i] * solution[j] * companies_covariances_matrix[i][j];
            }
        }
    }

    return profit - LAMBDA * sqrt(risk);
}

double PortfolioProblem::getProfit(const vector<double> &solution) {
    double profit = 0.0;
    for (int i = 0; i < N_companies; i++)
        if (solution[i] > TOLERANCE)
            profit += solution[i] * companies_base_profits[i];

    return profit;
}
