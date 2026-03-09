
#include "Individual.h"
using namespace std;

using namespace NGroupingChallenge;

const double CIndividual::d_UNSET_FITNESS_VALUE = -1;

CIndividual::CIndividual(COptEval& cEvaluator):
    c_gene_distribution(cEvaluator.iGetLowerBound(), cEvaluator.iGetUpperBound()),
    c_cross_distribution(0, cEvaluator.iGetNumberOfPoints() - 1),
    c_probability_distribution(0, 1),
    c_evaluator(cEvaluator),
    v_genotype(cEvaluator.iGetNumberOfPoints())
{
    c_random_engine.seed(random_device()());

    for (int & i : v_genotype) {
        i = c_gene_distribution(c_random_engine);
    }

    d_fitness = d_UNSET_FITNESS_VALUE;
}

CIndividual &CIndividual::operator=(const CIndividual &cOther) {
    v_genotype = cOther.v_genotype;
    d_fitness = cOther.d_fitness;
    return *this;
}

double CIndividual::dGetFitness() {
    if (d_fitness == d_UNSET_FITNESS_VALUE) {
        d_fitness = c_evaluator.dEvaluate(v_genotype.data());
    }
    return d_fitness;
}

void CIndividual::vMutate(double dMutProb) {
    d_fitness = d_UNSET_FITNESS_VALUE;
    for (int & i : v_genotype) {
        if (dMutProb >= c_probability_distribution(c_random_engine)) {
            i = c_gene_distribution(c_random_engine);
        }
    }
}

void CIndividual::vMutateGene(int iGene) {
    d_fitness = d_UNSET_FITNESS_VALUE;
    v_genotype[iGene] = c_gene_distribution(c_random_engine);
}

CIndividual CIndividual::cCrossover(const CIndividual &cOther, double dCrossProb) {

    if (dCrossProb < c_probability_distribution(c_random_engine)) {
        return *this;
    }

    CIndividual c_child(c_evaluator);

    int i_cross_point = c_cross_distribution(c_random_engine);

    for (int i=0; i<i_cross_point; i++) {
        c_child.v_genotype[i] = v_genotype[i];
    }
    for (int i = i_cross_point; i < v_genotype.size(); i++) {
        c_child.v_genotype[i] = cOther.v_genotype[i];
    }

    return c_child;
}
