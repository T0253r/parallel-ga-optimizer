#ifndef GROUPING_EVALUATOR_H
#define GROUPING_EVALUATOR_H

#include "Point.h"

#include <vector>



namespace NGroupingChallenge
{
	class CGroupingEvaluator
	{
	public:
		CGroupingEvaluator(int numberOfGroups, const std::vector<CPoint>& points);

		double dEvaluate(const int* solution) const;
		double dEvaluate(const std::vector<int>* solution) const;
		double dEvaluate(const std::vector<int>& solution) const;

		const std::vector<CPoint>& vGetPoints() const { return points; }

		int iGetNumberOfPoints() const { return (int)points.size(); };

		int iGetLowerBound() const { return 1; };
		int iGetUpperBound() const { return number_of_groups; }

	private:
		const double WRONG_VALUE = -1;

		int number_of_groups;
		std::vector<CPoint> points;
	};
}

#endif