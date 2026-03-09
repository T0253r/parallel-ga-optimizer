
#include "OptEval.h"
using namespace std;

using namespace NGroupingChallenge;


COptEval::COptEval(const CGroupingEvaluator* groupingEvaluator)
    : number_of_groups(groupingEvaluator->iGetUpperBound()), points(groupingEvaluator->vGetPoints())
{

}

COptEval::COptEval(const CGroupingEvaluator& groupingEvaluator)
    : number_of_groups(groupingEvaluator.iGetUpperBound()), points(groupingEvaluator.vGetPoints())
{

}

double COptEval::dEvaluate(const int* solution) const
{

    double distance_sum = 0;

    for (size_t i = 0; i + 1 < points.size(); i++)
    {
        for (size_t j = i + 1; j < points.size(); j++)
        {
            if (solution[i] == solution[j])
            {
                distance_sum += points[i].dCalculateDistance(points[j]);
            }
        }
    }

    return distance_sum;
}

double COptEval::dEvaluate(const vector<int>* solution) const
{
    if (!solution || solution->size() != points.size())
    {
        return WRONG_VALUE;
    }

    return dEvaluate(*solution);
}

double COptEval::dEvaluate(const vector<int>& solution) const
{
    if (solution.size() != points.size())
    {
        return WRONG_VALUE;
    }

    return dEvaluate(solution.data());
}