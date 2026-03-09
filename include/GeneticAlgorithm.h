
#ifndef GENETICALGORITHM_H
#define GENETICALGORITHM_H
#include <thread>

#include "Ecosystem.h"
#include "GaussianGroupingEvaluatorFactory.h"
#include "Individual.h"
#include "Island.h"
#include "OptEval.h"



namespace NGroupingChallenge {

    class CGeneticAlgorithm {

    public:

        explicit CGeneticAlgorithm(const CGroupingEvaluator& evaluator);

        void vInitialize();
        std::vector<int> vIteration();
        void vShutDown();

        double dGetBestFitness() const {return current_best_fitness;}

    private:

        int threads;
        int new_island_threshold;

        COptEval evaluator;

        std::vector<CEcosystem> ecosystems;
        std::vector<CIndividual> the_fittest;

        std::mutex the_fittest_mutex;
        std::condition_variable update_cv;

        double current_best_fitness;
        std::vector<int> current_best_solution;

        int pop_size;
        double cross_prob;
        double mut_prob;
        long int max_stagnation;

        void vCreateNewIslands();
        std::vector<int> vSyncBest();

    };
}

#endif //GENETICALGORITHM_H
