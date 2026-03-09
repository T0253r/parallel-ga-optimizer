#ifndef GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H
#define GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H

#include "GroupingEvaluator.h"
#include "Point.h"

#include <random>
#include <vector>



namespace NGroupingChallenge
{
	class CDimension
	{
	public:
		CDimension(double meanMin, double meanMax, double standardDeviationMin, double standardDeviationMax, std::mt19937& randomEngine);

		double dGenerateRandomMean();
		double dGenerateRandomStandardDeviation();

	private:
		const double d_DEFAULT_STANDARD_DEVIATION_VALUE = 1.0;

		std::uniform_real_distribution<double> mean_uni_dist;
		std::uniform_real_distribution<double> std_dev_uni_dist;
		std::mt19937& random_engine;
	};

	class CUnivariateGaussianDistribution
	{
	public:
		CUnivariateGaussianDistribution(double mean, double standardDeviation, std::mt19937& randomEngine);

		double dGenerateRandomNumber();

	private:
		std::normal_distribution<double> norm_dist;
		std::mt19937& random_engine;
	};

	class CMultivariateGaussianDistribution
	{
	public:
		CMultivariateGaussianDistribution(std::vector<CDimension>& dimensions, std::mt19937& randomEngine);

		CPoint cGenerateRandomPoint();

	private:
		std::vector<CUnivariateGaussianDistribution> univariate_gaussian_distributions;
	};

	class CGaussianGroupingEvaluatorFactory
	{
	public:
		CGaussianGroupingEvaluatorFactory(int numberOfGroups, int numberOfPoints, int numberOfMultivariateGaussianDistributions);

		CGaussianGroupingEvaluatorFactory& cAddDimension(double meanMin, double meanMax, double standardDeviationMin, double standardDeviationMax);

		CGroupingEvaluator* pcCreateEvaluator();
		CGroupingEvaluator* pcCreateEvaluator(unsigned int seed);

	private:
		const int i_NUMBER_OF_GROUPS_MIN_VALUE = 1;
		const int i_NUMBER_OF_POINTS_MIN_VALUE = 1;
		const int i_NUMBER_OF_MULTIVARIATE_GAUSSIAN_DISTRIBUTIONS_MIN_VALUE = 1;

		std::vector<CMultivariateGaussianDistribution>* create_multivariate_gaussian_distributions();
		std::vector<CPoint>* create_points(std::vector<CMultivariateGaussianDistribution>& multivariateGaussianDistributions);

		int number_of_groups;
		int number_of_points;
		int number_of_multivariate_gaussian_distributions;

		std::vector<CDimension> dimensions;
		std::mt19937 random_engine;
	};
}

#endif