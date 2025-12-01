#ifndef TEST_SELECTOR_H
#define TEST_SELECTOR_H

#include <vector>
#include "problem.h"
#include "test_constraints.h"

std::vector<BankProblem> TestProblems(
    const std::vector<BankProblem>& bank,
    const TestConstraints& constraints
);

#endif