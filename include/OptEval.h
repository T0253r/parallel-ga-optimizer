
#ifndef OPTEVAL_H
#define OPTEVAL_H
#include "GroupingEvaluator.h"



namespace NGroupingChallenge
{
    class COptEval {
    public:
        explicit COptEval(const CGroupingEvaluator* groupingEvaluator);
        explicit COptEval(const CGroupingEvaluator& groupingEvaluator);

        double dEvaluate(const int* solution) const;
        double dEvaluate(const std::vector<int>* solution) const;
        [[nodiscard]] double dEvaluate(const std::vector<int>& solution) const;

        [[nodiscard]] const std::vector<CPoint>& vGetPoints() const { return points; }

        [[nodiscard]] int iGetNumberOfPoints() const { return static_cast<int>(points.size()); }

        [[nodiscard]] int iGetLowerBound() const { return 1; }
        [[nodiscard]] int iGetUpperBound() const { return number_of_groups; }

    private:
        const double WRONG_VALUE = -1;

        int number_of_groups;
        const std::vector<CPoint>& points;

    };
}

#endif //OPTEVAL_H
