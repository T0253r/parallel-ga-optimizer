#include "GroupingEvaluator.h"
using namespace std;

using namespace NGroupingChallenge;

CGroupingEvaluator::CGroupingEvaluator(int numberOfGroups, const vector<CPoint>& points)
	: number_of_groups(numberOfGroups), points(points)
{

}

double CGroupingEvaluator::dEvaluate(const int* solution) const
{
	bool b_error = !solution || points.empty();

	double d_distance;
	double d_distance_sum = 0;

	for (size_t i = 0; i + 1 < points.size() && !b_error; i++)
	{
		if (solution[i] >= iGetLowerBound() && solution[i] <= iGetUpperBound())
		{
			for (size_t j = i + 1; j < points.size(); j++)
			{
				if (solution[i] == solution[j])
				{
					d_distance = points[i].dCalculateDistance(points[j]);

					if (d_distance >= 0)
					{
						d_distance_sum += 2.0 * points[i].dCalculateDistance(points[j]);
					}
					else
					{
						b_error = true;
					}
				}
			}
		}
		else
		{
			b_error = true;
		}
	}

	if (b_error)
	{
		return WRONG_VALUE;
	}

	return d_distance_sum;
}

double CGroupingEvaluator::dEvaluate(const vector<int>* solution) const
{
	if (!solution)
	{
		return WRONG_VALUE;
	}

	return dEvaluate(*solution);
}

double CGroupingEvaluator::dEvaluate(const vector<int>& solution) const
{
	if (solution.size() != points.size())
	{
		return WRONG_VALUE;
	}

	return dEvaluate(solution.data());
}