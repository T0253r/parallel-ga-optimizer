#include "Optimizer.h"
using namespace std;

using namespace NGroupingChallenge;

COptimizer::COptimizer(CGroupingEvaluator& evaluator)
	: evaluator(evaluator)
{
	random_device c_seed_generator;
	random_engine.seed(c_seed_generator());
}

void COptimizer::vInitialize()
{
	genetic_algorithm = new CGeneticAlgorithm(evaluator);
	genetic_algorithm->vInitialize();
}

void COptimizer::vRunIteration()
{
	current_best = genetic_algorithm->vIteration();
}
COptimizer::~COptimizer()
{
	if (genetic_algorithm) {
        genetic_algorithm->vShutDown();
		delete genetic_algorithm;
	}
}
