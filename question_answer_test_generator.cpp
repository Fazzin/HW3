#include <fstream>
#include <iostream>
#include <vector>

#include "problem.h"
#include "test_constraints.h"
#include "test_selector.h"

std::string BANK = "arithmetic_problems.tex";
std::string FILENAME = "question_answer_test.tex";
std::string TEX_HEADER = "questions_tex_header.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 20; // The test must have 20 problems.
int MIN_TOPIC = 3; // Each topic must be covered 
int MAX_TOPIC = 7; // by 3-7 problems.
int MIN_DIFFICULTY = 65; // Total difficulty (using the difficulty defined 
int MAX_DIFFICULTY = 75; // in the problem bank) must be 65-75.

int main() {
    // Read in problem list and convert to Problem objects
    std::vector<BankProblem> bank = BankProblem::problemList(BANK);

    TestConstraints constraints{
        NUM_PROBLEMS,
        MIN_TOPIC,
        MAX_TOPIC,
        MIN_DIFFICULTY,
        MAX_DIFFICULTY
    };

    // Generate the test problems
    std::vector<BankProblem> test = TestProblems(bank, constraints);

    // Open the file to write the test to
    std::ofstream outputFile(FILENAME); 
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << FILENAME << std::endl;
        return 1;
    }

    outputFile << "\\input{" << TEX_HEADER << "}\n";

    for (const BankProblem& p : test) {
        outputFile << "\\item " << "\\question{" << p.getQuestion() << "}\n" << "\\answer{" << p.getAnswer() << "}\n";
    }
    outputFile << "\\end{enumerate}\n\\end{document}\n";
    return 0;
}
