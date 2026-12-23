#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Todos los procesos llegan en t = 0
void run(const std::string& name, const std::vector<int>& burst, std::vector<int> order, int quantum) {
    auto left = burst;
    std::vector<int> wait(burst.size());
    int t = 0;
    std::cout << "\n== " << name << " ==\n";
    for (std::size_t i = 0; i < order.size(); ++i) {
        int p = order[i], run_time = std::min(left[p], quantum);
        std::cout << "[" << t << " P" << p + 1 << " " << t + run_time << "] ";
        t += run_time;
        left[p] -= run_time;
        if (left[p] > 0) order.push_back(p);
        else wait[p] = t - burst[p];
    }
    std::cout << '\n';
    for (std::size_t p = 0; p < burst.size(); ++p)
        std::cout << "P" << p + 1 << " espera " << wait[p] << ", retorno " << wait[p] + burst[p] << '\n';
    std::cout << "Espera promedio: " << std::accumulate(wait.begin(), wait.end(), 0.0) / wait.size() << '\n';
}

int main() {
    const std::vector<int> burst{8, 4, 9, 5};
    std::vector<int> order(burst.size());
    std::iota(order.begin(), order.end(), 0);
    run("FCFS", burst, order, 1000000);
    auto sjf = order;
    std::stable_sort(sjf.begin(), sjf.end(), [&](int a, int b) { return burst[a] < burst[b]; });
    run("SJF", burst, sjf, 1000000);
    run("Round Robin (q=4)", burst, order, 4);
}
