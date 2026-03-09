
#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H
#include <random>
#include <vector>

#include "OptEval.h"



namespace NGroupingChallenge {

    class CIndividual {

    public:
        explicit CIndividual(COptEval& cEvaluator);
        CIndividual(const CIndividual& cOther) = default;
        CIndividual& operator=(const CIndividual& cOther);


        void vMutate(double dMutProb);
        void vMutateGene(int iGene);
        CIndividual cCrossover(const CIndividual& cOther, double dCrossProb);
        double dGetFitness();
        std::vector<int>& vGetGenotype() { return v_genotype; }

    private:

        static const double d_UNSET_FITNESS_VALUE;

        std::uniform_int_distribution<> c_gene_distribution;
        std::uniform_int_distribution<> c_cross_distribution;
        std::uniform_real_distribution<> c_probability_distribution;
        std::mt19937 c_random_engine;

        COptEval& c_evaluator;
        std::vector<int> v_genotype;
        double d_fitness;

    };
}


#endif //INDIVIDUAL_H
