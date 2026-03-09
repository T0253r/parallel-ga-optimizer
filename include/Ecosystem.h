
#ifndef ECOSYSTEM_H
#define ECOSYSTEM_H
#include <condition_variable>
#include <thread>

#include "Island.h"



namespace NGroupingChallenge {
    class CEcosystem {
    public:
        CEcosystem(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation);
        ~CEcosystem();
        CEcosystem(CEcosystem&&) noexcept = default;
        CEcosystem& operator=(CEcosystem&&) noexcept = default;

        void vRunNewEpoch(std::vector<CIndividual>& vTheFittest, std::mutex& mTheFittestMutex, std::condition_variable& bUpdate);
        void vRunNewEpoch(int maxStagnationIncrease, std::vector<CIndividual>& vTheFittest, std::mutex& mTheFittestMutex, std::condition_variable& bUpdate);
        bool bIsDone() { return c_done; }

        double dGetBestFitness() const { return c_island.dGetBestFitness(); }
        std::vector<int> vGetBestSolution() const { return c_island.cGetTheFittest().vGetGenotype(); }


    private:

        int pop_size;
        double cross_prob;
        double mut_prob;
        long int max_stagnation;

        COptEval& evaluator;

        CIsland c_island;
        std::thread c_thread;
        volatile bool c_done;

    };
}



#endif //ECOSYSTEM_H
