#include "task.h"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <sstream>

using namespace std;

item_struct::item_struct(int initial_value, int initial_weight)
    : item_value(initial_value), item_weight(initial_weight) {}

branch_and_bound_solver::branch_and_bound_solver(int capacity, const vector<item_struct>& items)
    : knapsack_capacity(capacity), item_list(items), best_value_found(0) {
    item_count = (int)item_list.size();
    best_solution.assign(item_count, 0);
}

double branch_and_bound_solver::calculate_upper_bound(int current_level, int current_profit,
                                                       int current_weight,
                                                       const vector<item_struct>& sorted_items) {
    double upper_bound = (double)current_profit;
    int temporary_weight = current_weight;
    
    for (int index = current_level; index < item_count; index = index + 1) {
        if (temporary_weight + sorted_items[index].item_weight <= knapsack_capacity) {
            temporary_weight = temporary_weight + sorted_items[index].item_weight;
            upper_bound = upper_bound + (double)sorted_items[index].item_value;
        } else {
            int remaining_space = knapsack_capacity - temporary_weight;
            double fraction = (double)remaining_space / (double)sorted_items[index].item_weight;
            upper_bound = upper_bound + (double)sorted_items[index].item_value * fraction;
            index = item_count;
        }
    }
    
    return upper_bound;
}

vector<int> branch_and_bound_solver::get_greedy_solution(const vector<item_struct>& sorted_items) {
    vector<int> greedy_choice(item_count, 0);
    int current_weight = 0;
    int current_value = 0;
    
    for (int index = 0; index < item_count; index = index + 1) {
        if (current_weight + sorted_items[index].item_weight <= knapsack_capacity) {
            greedy_choice[index] = 1;
            current_weight = current_weight + sorted_items[index].item_weight;
            current_value = current_value + sorted_items[index].item_value;
        }
    }
    
    best_value_found = current_value;
    best_solution = greedy_choice;
    
    return greedy_choice;
}

void branch_and_bound_solver::recursive_search(int current_level, int current_profit, int current_weight,
                                                vector<int>& current_choice,
                                                const vector<item_struct>& sorted_items,
                                                const vector<int>& original_indices) {
    if (current_level == item_count) {
        if (current_profit > best_value_found) {
            best_value_found = current_profit;
            for (int index = 0; index < item_count; index = index + 1) {
                best_solution[index] = current_choice[index];
            }
        }
        return;
    }
    
    if (current_weight + sorted_items[current_level].item_weight <= knapsack_capacity) {
        current_choice[current_level] = 1;
        recursive_search(current_level + 1,
                        current_profit + sorted_items[current_level].item_value,
                        current_weight + sorted_items[current_level].item_weight,
                        current_choice, sorted_items, original_indices);
        current_choice[current_level] = 0;
    }
    
    double upper_bound = calculate_upper_bound(current_level + 1, current_profit,
                                                current_weight, sorted_items);
    if (upper_bound > (double)best_value_found) {
        current_choice[current_level] = 0;
        recursive_search(current_level + 1, current_profit, current_weight,
                        current_choice, sorted_items, original_indices);
    }
}

pair<vector<int>, int> branch_and_bound_solver::solve_problem() {
    vector<pair<double, int>> value_weight_ratios;
    for (int index = 0; index < item_count; index = index + 1) {
        double ratio = (double)item_list[index].item_value / (double)item_list[index].item_weight;
        value_weight_ratios.push_back({ratio, index});
    }
    
    for (int first = 0; first < item_count - 1; first = first + 1) {
        for (int second = first + 1; second < item_count; second = second + 1) {
            if (value_weight_ratios[first].first < value_weight_ratios[second].first) {
                pair<double, int> temporary = value_weight_ratios[first];
                value_weight_ratios[first] = value_weight_ratios[second];
                value_weight_ratios[second] = temporary;
            }
        }
    }
    
    vector<item_struct> sorted_items;
    vector<int> original_indices;
    for (int index = 0; index < item_count; index = index + 1) {
        int original_position = value_weight_ratios[index].second;
        sorted_items.push_back(item_list[original_position]);
        original_indices.push_back(original_position);
    }
    
    get_greedy_solution(sorted_items);
    
    vector<int> current_choice(item_count, 0);
    recursive_search(0, 0, 0, current_choice, sorted_items, original_indices);
    
    vector<int> final_solution(item_count, 0);
    for (int index = 0; index < item_count; index = index + 1) {
        final_solution[original_indices[index]] = best_solution[index];
    }
    
    return {final_solution, best_value_found};
}

void branch_and_bound_solver::print_solution(const vector<int>& solution, int total_value) {
    int total_weight = 0;
    int selected_count = 0;
    
    for (int index = 0; index < item_count; index = index + 1) {
        if (solution[index] == 1) {
            total_weight = total_weight + item_list[index].item_weight;
            selected_count = selected_count + 1;
        }
    }
    
    cout << "Метод ветвей и границ:" << endl;
    cout << "  Суммарная ценность: " << total_value << endl;
    cout << "  Суммарный вес: " << total_weight << " из " << knapsack_capacity << endl;
    cout << "  Выбрано предметов: " << selected_count << endl;
}

genetic_algorithm_solver::population_individual::population_individual(int number_of_items)
    : gene_sequence(number_of_items, 0), fitness_value(0), total_weight(0) {}

genetic_algorithm_solver::genetic_algorithm_solver(int capacity, const vector<item_struct>& items)
    : knapsack_capacity(capacity), item_list(items),
      random_generator((unsigned int)chrono::steady_clock::now().time_since_epoch().count()),
      best_individual_found((int)item_list.size()) {
    
    item_count = (int)item_list.size();
    population_size = 200;
    mutation_probability = 0.01;
    crossover_probability = 0.8;
    maximum_generations = 300;
    elite_count = 2;
    
    best_individual_found.fitness_value = 0;
}

vector<int> genetic_algorithm_solver::get_greedy_initial_solution() {
    vector<pair<double, int>> value_weight_ratios;
    for (int index = 0; index < item_count; index = index + 1) {
        double ratio = (double)item_list[index].item_value / (double)item_list[index].item_weight;
        value_weight_ratios.push_back({ratio, index});
    }
    
    for (int first = 0; first < item_count - 1; first = first + 1) {
        for (int second = first + 1; second < item_count; second = second + 1) {
            if (value_weight_ratios[first].first < value_weight_ratios[second].first) {
                pair<double, int> temporary = value_weight_ratios[first];
                value_weight_ratios[first] = value_weight_ratios[second];
                value_weight_ratios[second] = temporary;
            }
        }
    }
    
    vector<int> greedy_solution(item_count, 0);
    int current_weight = 0;
    
    for (int index = 0; index < item_count; index = index + 1) {
        int item_position = value_weight_ratios[index].second;
        if (current_weight + item_list[item_position].item_weight <= knapsack_capacity) {
            greedy_solution[item_position] = 1;
            current_weight = current_weight + item_list[item_position].item_weight;
        }
    }
    
    return greedy_solution;
}

void genetic_algorithm_solver::evaluate_individual(population_individual& individual) {
    individual.total_weight = 0;
    individual.fitness_value = 0;
    
    for (int index = 0; index < item_count; index = index + 1) {
        if (individual.gene_sequence[index] == 1) {
            individual.total_weight = individual.total_weight + item_list[index].item_weight;
            individual.fitness_value = individual.fitness_value + item_list[index].item_value;
        }
    }
}

void genetic_algorithm_solver::repair_individual(population_individual& individual) {
    if (individual.total_weight <= knapsack_capacity) {
        return;
    }
    
    vector<int> taken_indices;
    for (int index = 0; index < item_count; index = index + 1) {
        if (individual.gene_sequence[index] == 1) {
            taken_indices.push_back(index);
        }
    }
    
    int taken_count = (int)taken_indices.size();
    for (int first = 0; first < taken_count - 1; first = first + 1) {
        for (int second = first + 1; second < taken_count; second = second + 1) {
            double ratio_first = (double)item_list[taken_indices[first]].item_value /
                                 (double)item_list[taken_indices[first]].item_weight;
            double ratio_second = (double)item_list[taken_indices[second]].item_value /
                                  (double)item_list[taken_indices[second]].item_weight;
            if (ratio_first < ratio_second) {
                int temporary = taken_indices[first];
                taken_indices[first] = taken_indices[second];
                taken_indices[second] = temporary;
            }
        }
    }
    
    while (individual.total_weight > knapsack_capacity) {
        if (taken_indices.empty()) {
            break;
        }
        int worst_index = taken_indices.back();
        individual.gene_sequence[worst_index] = 0;
        individual.total_weight = individual.total_weight - item_list[worst_index].item_weight;
        individual.fitness_value = individual.fitness_value - item_list[worst_index].item_value;
        taken_indices.pop_back();
    }
}

void genetic_algorithm_solver::initialize_population() {
    current_population.clear();
    
    vector<int> greedy_solution = get_greedy_initial_solution();
    uniform_int_distribution<int> bit_distribution(0, 1);
    
    for (int individual_index = 0; individual_index < population_size; individual_index = individual_index + 1) {
        population_individual new_individual(item_count);
        
        if (individual_index == 0) {
            for (int gene_index = 0; gene_index < item_count; gene_index = gene_index + 1) {
                new_individual.gene_sequence[gene_index] = greedy_solution[gene_index];
            }
        } else {
            for (int gene_index = 0; gene_index < item_count; gene_index = gene_index + 1) {
                new_individual.gene_sequence[gene_index] = bit_distribution(random_generator);
            }
        }
        
        evaluate_individual(new_individual);
        repair_individual(new_individual);
        current_population.push_back(new_individual);
    }
}

genetic_algorithm_solver::population_individual
genetic_algorithm_solver::tournament_selection() {
    uniform_int_distribution<int> index_distribution(0, population_size - 1);
    
    population_individual best_competitor = current_population[index_distribution(random_generator)];
    
    for (int tournament_round = 1; tournament_round < 3; tournament_round = tournament_round + 1) {
        population_individual contender = current_population[index_distribution(random_generator)];
        if (contender.fitness_value > best_competitor.fitness_value) {
            best_competitor = contender;
        }
    }
    
    return best_competitor;
}

void genetic_algorithm_solver::perform_crossover(const population_individual& parent_one,
                                                   const population_individual& parent_two,
                                                   population_individual& child_one,
                                                   population_individual& child_two) {
    uniform_real_distribution<double> probability_distribution(0.0, 1.0);
    uniform_int_distribution<int> point_distribution(1, item_count - 1);
    
    child_one = population_individual(item_count);
    child_two = population_individual(item_count);
    
    if (probability_distribution(random_generator) < crossover_probability) {
        int crossover_point = point_distribution(random_generator);
        
        for (int gene_index = 0; gene_index < item_count; gene_index = gene_index + 1) {
            if (gene_index < crossover_point) {
                child_one.gene_sequence[gene_index] = parent_one.gene_sequence[gene_index];
                child_two.gene_sequence[gene_index] = parent_two.gene_sequence[gene_index];
            } else {
                child_one.gene_sequence[gene_index] = parent_two.gene_sequence[gene_index];
                child_two.gene_sequence[gene_index] = parent_one.gene_sequence[gene_index];
            }
        }
    } else {
        for (int gene_index = 0; gene_index < item_count; gene_index = gene_index + 1) {
            child_one.gene_sequence[gene_index] = parent_one.gene_sequence[gene_index];
            child_two.gene_sequence[gene_index] = parent_two.gene_sequence[gene_index];
        }
    }
    
    evaluate_individual(child_one);
    evaluate_individual(child_two);
    repair_individual(child_one);
    repair_individual(child_two);
}

void genetic_algorithm_solver::perform_mutation(population_individual& individual) {
    uniform_real_distribution<double> probability_distribution(0.0, 1.0);
    
    for (int gene_index = 0; gene_index < item_count; gene_index = gene_index + 1) {
        if (probability_distribution(random_generator) < mutation_probability) {
            if (individual.gene_sequence[gene_index] == 0) {
                individual.gene_sequence[gene_index] = 1;
            } else {
                individual.gene_sequence[gene_index] = 0;
            }
        }
    }
    
    evaluate_individual(individual);
    repair_individual(individual);
}

void genetic_algorithm_solver::update_best_individual() {
    for (int individual_index = 0; individual_index < population_size; individual_index = individual_index + 1) {
        if (current_population[individual_index].fitness_value > best_individual_found.fitness_value) {
            best_individual_found = current_population[individual_index];
        }
    }
}

pair<vector<int>, int> genetic_algorithm_solver::solve_problem() {
    initialize_population();
    update_best_individual();
    
    int generations_without_improvement = 0;
    int last_best_value = best_individual_found.fitness_value;
    
    for (int generation = 0; generation < maximum_generations; generation = generation + 1) {
        vector<population_individual> new_population;
        
        for (int first = 0; first < population_size - 1; first = first + 1) {
            for (int second = first + 1; second < population_size; second = second + 1) {
                if (current_population[first].fitness_value < current_population[second].fitness_value) {
                    population_individual temporary = current_population[first];
                    current_population[first] = current_population[second];
                    current_population[second] = temporary;
                }
            }
        }
        
        for (int elite_index = 0; elite_index < elite_count; elite_index = elite_index + 1) {
            if (elite_index < population_size) {
                new_population.push_back(current_population[elite_index]);
            }
        }
        
        while ((int)new_population.size() < population_size) {
            population_individual parent_one = tournament_selection();
            population_individual parent_two = tournament_selection();
            population_individual child_one(item_count);
            population_individual child_two(item_count);
            
            perform_crossover(parent_one, parent_two, child_one, child_two);
            perform_mutation(child_one);
            perform_mutation(child_two);
            
            new_population.push_back(child_one);
            if ((int)new_population.size() < population_size) {
                new_population.push_back(child_two);
            }
        }
        
        current_population = new_population;
        update_best_individual();
        
        if (best_individual_found.fitness_value > last_best_value) {
            last_best_value = best_individual_found.fitness_value;
            generations_without_improvement = 0;
        } else {
            generations_without_improvement = generations_without_improvement + 1;
        }
        
        if (generations_without_improvement > 50) {
            generation = maximum_generations;
        }
    }
    
    return {best_individual_found.gene_sequence, best_individual_found.fitness_value};
}

void genetic_algorithm_solver::print_solution(const vector<int>& solution, int total_value) {
    int total_weight = 0;
    int selected_count = 0;
    
    for (int index = 0; index < item_count; index = index + 1) {
        if (solution[index] == 1) {
            total_weight = total_weight + item_list[index].item_weight;
            selected_count = selected_count + 1;
        }
    }
    
    cout << "Генетический алгоритм:" << endl;
    cout << "  Суммарная ценность: " << total_value << endl;
    cout << "  Суммарный вес: " << total_weight << " из " << knapsack_capacity << endl;
    cout << "  Выбрано предметов: " << selected_count << endl;
}
