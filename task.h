#ifndef TASK_H
#define TASK_H

#include <vector>
#include <random>
#include <chrono>

struct item_struct {
    int item_value;
    int item_weight;
    item_struct(int initial_value = 0, int initial_weight = 0);
};

class branch_and_bound_solver {
private:
    int item_count;
    int knapsack_capacity;
    std::vector<item_struct> item_list;
    std::vector<int> best_solution;
    int best_value_found;
    
    double calculate_upper_bound(int current_level, int current_profit,
                                  int current_weight, const std::vector<item_struct>& sorted_items);
    
    void recursive_search(int current_level, int current_profit, int current_weight,
                          std::vector<int>& current_choice,
                          const std::vector<item_struct>& sorted_items,
                          const std::vector<int>& original_indices);
    
    std::vector<int> get_greedy_solution(const std::vector<item_struct>& sorted_items);
    
public:
    branch_and_bound_solver(int capacity, const std::vector<item_struct>& items);
    
    std::pair<std::vector<int>, int> solve_problem();
    void print_solution(const std::vector<int>& solution, int total_value);
};

class genetic_algorithm_solver {
private:
    int item_count;
    int knapsack_capacity;
    std::vector<item_struct> item_list;
    std::mt19937 random_generator;
    
    int population_size;
    double mutation_probability;
    double crossover_probability;
    int maximum_generations;
    int elite_count;
    
    struct population_individual {
        std::vector<int> gene_sequence;
        int fitness_value;
        int total_weight;
        
        population_individual(int number_of_items);
    };
    
    std::vector<population_individual> current_population;
    population_individual best_individual_found;
    
    void evaluate_individual(population_individual& individual);
    void repair_individual(population_individual& individual);
    void initialize_population();
    population_individual tournament_selection();
    void perform_crossover(const population_individual& parent_one,
                          const population_individual& parent_two,
                          population_individual& child_one,
                          population_individual& child_two);
    void perform_mutation(population_individual& individual);
    void update_best_individual();
    std::vector<int> get_greedy_initial_solution();
    
public:
    genetic_algorithm_solver(int capacity, const std::vector<item_struct>& items);
    
    std::pair<std::vector<int>, int> solve_problem();
    void print_solution(const std::vector<int>& solution, int total_value);
};

#endif
