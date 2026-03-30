#include "task.h"
#include <iostream>
#include <sstream>
#include <chrono>

using namespace std;

vector<item_struct> parse_input_data(const string& input_data) {
    vector<item_struct> parsed_items;
    istringstream data_stream(input_data);
    string current_line;
    
    getline(data_stream, current_line);
    while (current_line.empty() && getline(data_stream, current_line)) {
    }
    
    int number_of_items;
    int capacity_value;
    data_stream >> number_of_items >> capacity_value;
    
    for (int item_index = 0; item_index < number_of_items; item_index = item_index + 1) {
        getline(data_stream, current_line);
        while (current_line.empty() && getline(data_stream, current_line)) {
        }
        
        istringstream line_stream(current_line);
        int item_value;
        int item_weight;
        line_stream >> item_value >> item_weight;
        parsed_items.push_back(item_struct(item_value, item_weight));
    }
    
    return parsed_items;
}

int main() {
    string knapsack_data = R"(
45 58181
1945 4990
321 1142
2945 7390
4136 10372
1107 3114
1022 2744
1101 3102
2890 7280
47019 112738
1530 3960
3432 8564
2165 5630
1703 4506
1106 3112
370 1240
657 2014
962 2624
1060 3020
805 2310
689 2078
1513 3926
3878 9656
13504 32708
1865 4830
667 2034
1833 4766
16553 40006
1261 3422
2593 6686
1170 3240
794 2288
671 2042
7421 18142
6009 14718
1767 4634
2622 6744
831 2362
701 2102
5222 12944
3086 7872
900 2500
3121 7942
1029 2958
52555 126010
389 1278
)";
    
    vector<item_struct> items = parse_input_data(knapsack_data);
    int number_of_items = (int)items.size();
    int knapsack_capacity = 58181;
    
    cout << "РЕШАТЕЛЬ ЗАДАЧИ О РЮКЗАКЕ" << endl;
    cout << "Количество предметов: " << number_of_items << endl;
    cout << "Вместимость рюкзака: " << knapsack_capacity << endl;
    cout << endl;
    
    cout << "МЕТОД ВЕТВЕЙ И ГРАНИЦ" << endl;
    chrono::high_resolution_clock::time_point start_time = chrono::high_resolution_clock::now();
    
    branch_and_bound_solver bb_solver(knapsack_capacity, items);
    pair<vector<int>, int> bb_result = bb_solver.solve_problem();
    
    chrono::high_resolution_clock::time_point end_time = chrono::high_resolution_clock::now();
    chrono::milliseconds bb_duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
    
    bb_solver.print_solution(bb_result.first, bb_result.second);
    cout << "  Время выполнения: " << bb_duration.count() << " мс" << endl;
    cout << endl;
    
    cout << " ГЕНЕТИЧЕСКИЙ АЛГОРИТМ " << endl;
    start_time = chrono::high_resolution_clock::now();
    
    genetic_algorithm_solver ga_solver(knapsack_capacity, items);
    pair<vector<int>, int> ga_result = ga_solver.solve_problem();
    
    end_time = chrono::high_resolution_clock::now();
    chrono::milliseconds ga_duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
    
    ga_solver.print_solution(ga_result.first, ga_result.second);
    cout << "  Время выполнения: " << ga_duration.count() << " мс" << endl;
    cout << endl;
    
    cout << "СРАВНЕНИЕ " << endl;
    cout << "Результат метода ветвей и границ: " << bb_result.second << endl;
    cout << "Результат генетического алгоритма: " << ga_result.second << endl;
    
    if (bb_result.second >= ga_result.second) {
        cout << "Лучшее решение: Метод ветвей и границ" << endl;
    } else {
        cout << "Лучшее решение: Генетический алгоритм" << endl;
    }
    
    return 0;
}
