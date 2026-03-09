#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "GroupingEvaluator.h"

#include <iostream>
#include <numeric>
#include <random>
#include <vector>

#include "GeneticAlgorithm.h"



namespace NGroupingChallenge
{
	class COptimizer
	{
	public:
		COptimizer(CGroupingEvaluator& evaluator); 
		~COptimizer();

		void vInitialize();
		void vRunIteration();

		std::vector<int>* pvGetCurrentBest() { return &current_best; } 

	private:
		CGroupingEvaluator& evaluator; 
		std::mt19937 random_engine; 
		std::vector<int> current_best; 

		CGeneticAlgorithm* genetic_algorithm = nullptr;

	};
}

#endif