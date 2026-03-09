#include "GaussianGroupingEvaluatorFactory.h"
using namespace std;

using namespace NGroupingChallenge;

CDimension::CDimension(double meanMin, double meanMax, double standardDeviationMin, double standardDeviationMax, mt19937 &randomEngine)
	: mean_uni_dist(min(meanMin, meanMax), max(meanMin, meanMax)), 
	std_dev_uni_dist(min(standardDeviationMin, standardDeviationMax), max(standardDeviationMin, standardDeviationMax)),
	random_engine(randomEngine)
{

}

double CDimension::dGenerateRandomMean()
{
	return mean_uni_dist(random_engine);
}

double CDimension::dGenerateRandomStandardDeviation()
{
	double d_standard_deviation = std_dev_uni_dist(random_engine);

	if (d_standard_deviation <= 0)
	{
		d_standard_deviation = d_DEFAULT_STANDARD_DEVIATION_VALUE;
	}

	return d_standard_deviation;
}

CUnivariateGaussianDistribution::CUnivariateGaussianDistribution(double mean, double standardDeviation, mt19937& randomEngine)
	: norm_dist(mean, standardDeviation), random_engine(randomEngine)
{

}

double CUnivariateGaussianDistribution::dGenerateRandomNumber()
{
	return norm_dist(random_engine);
}

CMultivariateGaussianDistribution::CMultivariateGaussianDistribution(vector<CDimension>& dimensions, mt19937& randomEngine)
{
	univariate_gaussian_distributions.reserve(dimensions.size());

	for (size_t i = 0; i < dimensions.size(); i++)
	{
		univariate_gaussian_distributions.push_back(CUnivariateGaussianDistribution(dimensions[i].dGenerateRandomMean(), dimensions[i].dGenerateRandomStandardDeviation(), randomEngine));
	}
}

CPoint CMultivariateGaussianDistribution::cGenerateRandomPoint()
{
	CPoint c_point;

	for (size_t i = 0; i < univariate_gaussian_distributions.size(); i++)
	{
		c_point.vAddCoordinate(univariate_gaussian_distributions[i].dGenerateRandomNumber());
	}

	return c_point;
}

CGaussianGroupingEvaluatorFactory::CGaussianGroupingEvaluatorFactory(int numberOfGroups, int numberOfPoints, int numberOfMultivariateGaussianDistributions)
	: number_of_groups(max(numberOfGroups, i_NUMBER_OF_GROUPS_MIN_VALUE)), 
	number_of_points(max(numberOfPoints, i_NUMBER_OF_GROUPS_MIN_VALUE)), 
	number_of_multivariate_gaussian_distributions(max(numberOfMultivariateGaussianDistributions, i_NUMBER_OF_MULTIVARIATE_GAUSSIAN_DISTRIBUTIONS_MIN_VALUE))
{

}

CGaussianGroupingEvaluatorFactory& CGaussianGroupingEvaluatorFactory::cAddDimension(double meanMin, double meanMax, double standardDeviationMin, double standardDeviationMax)
{
	dimensions.push_back(CDimension(meanMin, meanMax, standardDeviationMin, standardDeviationMax, random_engine));

	return *this;
}

CGroupingEvaluator* CGaussianGroupingEvaluatorFactory::pcCreateEvaluator()
{
	random_device c_seed_generator;

	return pcCreateEvaluator(c_seed_generator());
}

CGroupingEvaluator* CGaussianGroupingEvaluatorFactory::pcCreateEvaluator(unsigned int seed)
{
	random_engine.seed(seed);

	vector<CMultivariateGaussianDistribution>* pv_multivariate_gaussian_distributions = create_multivariate_gaussian_distributions();
	vector<CPoint>* ppoints = create_points(*pv_multivariate_gaussian_distributions);

	CGroupingEvaluator* pc_evaluator = new CGroupingEvaluator(number_of_groups, *ppoints);

	delete pv_multivariate_gaussian_distributions;
	delete ppoints;

	return pc_evaluator;
}

vector<CMultivariateGaussianDistribution>* CGaussianGroupingEvaluatorFactory::create_multivariate_gaussian_distributions()
{
	vector<CMultivariateGaussianDistribution>* pv_multivariate_gaussian_distributions = new vector<CMultivariateGaussianDistribution>();

	pv_multivariate_gaussian_distributions->reserve(number_of_multivariate_gaussian_distributions);

	for (int i = 0; i < number_of_multivariate_gaussian_distributions; i++)
	{
		pv_multivariate_gaussian_distributions->push_back(CMultivariateGaussianDistribution(dimensions, random_engine));
	}

	return pv_multivariate_gaussian_distributions;
}

vector<CPoint>* CGaussianGroupingEvaluatorFactory::create_points(vector<CMultivariateGaussianDistribution>& multivariateGaussianDistributions)
{
	vector<CPoint>* ppoints = new vector<CPoint>();

	ppoints->reserve(number_of_points);

	uniform_int_distribution<size_t> c_multivariate_gaussian_selection_uniform_distribution(0, multivariateGaussianDistributions.size() - 1);

	for (int i = 0; i < number_of_points; i++)
	{
		size_t i_multivariate_gaussian_distribution_index = c_multivariate_gaussian_selection_uniform_distribution(random_engine);

		ppoints->push_back(multivariateGaussianDistributions[i_multivariate_gaussian_distribution_index].cGenerateRandomPoint());
	}

	return ppoints;
}