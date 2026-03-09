
#include "GeneticAlgorithm.h"
using namespace std;

#include <iostream>
#include <thread>

using namespace NGroupingChallenge;

CGeneticAlgorithm::CGeneticAlgorithm(const CGroupingEvaluator& evaluator):
    evaluator(evaluator)
{
    threads = std::thread::hardware_concurrency();
    if (threads == 0) threads = 2; // fallback
    new_island_threshold = 2;
    current_best_fitness = numeric_limits<double>::max();
    current_best_solution = vector<int>(evaluator.iGetNumberOfPoints(), 1);
    pop_size = 20; // Reduced for quick demo
    cross_prob = 0.8;
    mut_prob = 0.1;
    max_stagnation = 50; // Reduced for quick demo

}

void CGeneticAlgorithm::vInitialize() {

    ecosystems.reserve(threads);
    for (int i=0; i < threads; i++) {
        ecosystems.emplace_back(evaluator, pop_size, cross_prob, mut_prob, max_stagnation);
        ecosystems.back().vRunNewEpoch(the_fittest, the_fittest_mutex, update_cv);
    }
}

vector<int> CGeneticAlgorithm::vIteration() {

    unique_lock<mutex> c_lock(the_fittest_mutex);
    update_cv.wait(c_lock);

    if (the_fittest.size() >= new_island_threshold) {
        vCreateNewIslands();
    }

    return vSyncBest();
}

void CGeneticAlgorithm::vCreateNewIslands() {

    for (auto & v_ecosystem : ecosystems) {
        if (v_ecosystem.bIsDone()) {
            cout << "Spawning new island evaluation epoch..." << endl;
            v_ecosystem.vRunNewEpoch(max_stagnation, the_fittest, the_fittest_mutex, update_cv);
        }
    }
    the_fittest.clear();

}

vector<int> CGeneticAlgorithm::vSyncBest() {
    for (auto & ecosystem : ecosystems) {
        if (ecosystem.dGetBestFitness() < current_best_fitness) {
            current_best_fitness = ecosystem.dGetBestFitness();
            current_best_solution = ecosystem.vGetBestSolution();
        }
    }
    return current_best_solution;
}

void CGeneticAlgorithm::vShutDown() {

    int i_still_running = ecosystems.size();
    while (i_still_running > 0) {
        {
            unique_lock<mutex> c_lock(the_fittest_mutex);
            update_cv.wait_for(c_lock, std::chrono::milliseconds(50));
        }

        vSyncBest();

        i_still_running = 0;
        for (auto & ecosystem : ecosystems) {
            if (!ecosystem.bIsDone()) {
                i_still_running++;
            }
        }
    }
}