#include "GaussianGroupingEvaluatorFactory.h"
#include "GroupingEvaluator.h"
#include "Optimizer.h"

using namespace NGroupingChallenge;
using std::unique_ptr;
using std::cout;
using std::endl;

int main()
{
	cout << "--- Grouping Challenge Genetic Algorithm ---" << endl;
	cout << "Initializing Evaluator Factory..." << endl;
	CGaussianGroupingEvaluatorFactory evaluator_factory(5, 100, 5);

	evaluator_factory
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0);

	unique_ptr<CGroupingEvaluator> evaluator(evaluator_factory.pcCreateEvaluator(0));

	cout << "Initializing Optimizer..." << endl;
	COptimizer optimizer(*evaluator);

	optimizer.vInitialize();

	const long int iterations = 500; // Reduced for a quick demo
	cout << "Starting optimization for " << iterations << " iterations..." << endl;

	for (long int i = 0; i < iterations; i++)
	{
		optimizer.vRunIteration();
		if ((i + 1) % 50 == 0) {
			cout << "Iteration " << (i + 1) << "/" << iterations 
			     << " - Current Best Fitness: " 
			     << evaluator->dEvaluate(optimizer.pvGetCurrentBest()->data()) << endl;
		}
	}

	cout << "Optimization Finished!" << endl;
	return 0;
}