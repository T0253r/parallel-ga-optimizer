
#ifndef ISLAND_H
#define ISLAND_H
#include <condition_variable>
#include <mutex>

#include "Individual.h"
#include "OptEval.h"



namespace NGroupingChallenge {
    class CIsland {
    public:
        CIsland(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation);
        CIsland(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation, std::vector<CIndividual>& founders);
        CIsland& operator=(const CIsland& cOther);

        void vRunEpoch(std::vector<CIndividual>& vTheFittest, std::mutex& mTheFittestMutex, std::condition_variable& bUpdate, volatile bool& bDone);
        [[nodiscard]] CIndividual cGetTheFittest() const {return the_fittest;};
        [[nodiscard]] double dGetBestFitness() const {return current_best_fitness;};

    private:
        COptEval& evaluator;

        double current_best_fitness;
        CIndividual the_fittest;
        std::vector<CIndividual> population;

        std::uniform_int_distribution<> individual_distribution;
        std::mt19937 random_engine;

        int pop_size;
        double cross_prob;
        double mut_prob;

        long int stagnation;
        long int max_stagnation;

        void checkForBestSolution(CIndividual& cIndividual, std::condition_variable& bUpdate);
        CIndividual cCreateChild();
    };
}


#endif //ISLAND_H
