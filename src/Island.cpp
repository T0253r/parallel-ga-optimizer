
#include "Island.h"
using namespace std;

#include <condition_variable>

using namespace NGroupingChallenge;

CIsland::CIsland(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation):
evaluator(evaluator),
the_fittest(evaluator)
{
    random_engine.seed(random_device()());
    pop_size = popSize;
    cross_prob = crossProb;
    mut_prob = mutProb;
    max_stagnation = maxStagnation;
    individual_distribution = uniform_int_distribution<>(0, pop_size - 1);
    stagnation = 0;
    current_best_fitness = numeric_limits<double>::max();

    for (int i = 0; i < pop_size; i++) {
        population.emplace_back(evaluator);
    }
    stagnation = 0;
}

CIsland::CIsland(COptEval& evaluator, int popSize, double crossProb, double mutProb, long int maxStagnation, vector<CIndividual>& founders):
evaluator(evaluator),
the_fittest(evaluator)
{
    random_engine.seed(random_device()());
    pop_size = popSize;
    cross_prob = crossProb;
    mut_prob = mutProb;
    max_stagnation = maxStagnation;
    individual_distribution = uniform_int_distribution<>(0, pop_size - 1);
    stagnation = 0;
    current_best_fitness = numeric_limits<double>::max();

    for (int i=0; i<pop_size; i++) {
        population.push_back(founders[i%founders.size()]);
    }
}

CIsland& CIsland::operator=(const CIsland& cOther) {
    the_fittest = cOther.the_fittest;
    current_best_fitness = cOther.current_best_fitness;
    population = cOther.population;
    individual_distribution = cOther.individual_distribution;
    random_engine = cOther.random_engine;
    pop_size = cOther.pop_size;
    cross_prob = cOther.cross_prob;
    mut_prob = cOther.mut_prob;
    stagnation = cOther.stagnation;
    max_stagnation = cOther.max_stagnation;
    return *this;
}

void CIsland::vRunEpoch(vector<CIndividual>& vTheFittest, mutex& mTheFittestMutex, condition_variable& bUpdate, volatile bool& bDone) {

    while (stagnation < max_stagnation) {

        stagnation++;
        vector<CIndividual> v_new_population;
        while (v_new_population.size() < pop_size) {

            CIndividual child = cCreateChild();
            child.vMutate(mut_prob);
            checkForBestSolution(child, bUpdate);
            v_new_population.push_back(child);

        }

        population = v_new_population;
    }

    unique_lock lock{mTheFittestMutex};
    vTheFittest.push_back(the_fittest);
    bDone = true;
    bUpdate.notify_all();
}

void CIsland::checkForBestSolution(CIndividual &cIndividual, condition_variable& bUpdate) {
    if (cIndividual.dGetFitness() < current_best_fitness) {
        current_best_fitness = cIndividual.dGetFitness();
        the_fittest = cIndividual;
        stagnation = 0;
        bUpdate.notify_all();
    }
}

CIndividual CIsland::cCreateChild() {
    int parent1;
    int parent2;

    int candidate1 = individual_distribution(random_engine);
    int candidate2 = individual_distribution(random_engine);

    if (population[candidate1].dGetFitness() < population[candidate2].dGetFitness()) {
        parent1 = candidate1;
    } else {
        parent1 = candidate2;
    }

    candidate1 = individual_distribution(random_engine);
    candidate2 = individual_distribution(random_engine);

    if (population[candidate1].dGetFitness() < population[candidate2].dGetFitness()) {
        parent2 = candidate1;
    } else {
        parent2 = candidate2;
    }

    return population[parent1].cCrossover(population[parent2], cross_prob);
}



