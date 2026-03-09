
#include "Ecosystem.h"
using namespace std;

using namespace NGroupingChallenge;

CEcosystem::CEcosystem(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation):
    evaluator(evaluator),
    c_island(evaluator, popSize, crossProb, mutProb, maxStagnation)
{
    c_done = false;
    pop_size = popSize;
    cross_prob = crossProb;
    mut_prob = mutProb;
    max_stagnation = maxStagnation;
}

void CEcosystem::vRunNewEpoch(vector<CIndividual> &vTheFittest, mutex &mTheFittestMutex, condition_variable& cUpdate)
{
    c_done = false;
    if (c_thread.joinable())
    {
        c_thread.join();
    }
    c_thread = thread(&CIsland::vRunEpoch, &c_island, ref(vTheFittest), ref(mTheFittestMutex), ref(cUpdate), ref(c_done));
}

void CEcosystem::vRunNewEpoch(int maxStagnationIncrease,vector<CIndividual> &vTheFittest, mutex &mTheFittestMutex, condition_variable& cUpdate)
{
    c_done = false;
    max_stagnation += maxStagnationIncrease;
    c_island = CIsland(evaluator, pop_size, cross_prob, mut_prob, max_stagnation, vTheFittest);
    c_thread.join();
    c_thread = thread(&CIsland::vRunEpoch, &c_island, ref(vTheFittest), ref(mTheFittestMutex), ref(cUpdate), ref(c_done));
}
CEcosystem::~CEcosystem()
{
    if (c_thread.joinable()) {
        c_thread.join();
    }
}
