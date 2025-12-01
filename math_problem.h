#ifndef MATH_PROBLEM_H
#define MATH_PROBLEM_H
#include <string>
#include <vector>
#include "problem.h"

class MathProblem : public Problem {
    public:
        explicit MathProblem(const std::string& raw);
        std::string getQuestion() const override;
        std::string getAnswer() const override;
        std::string getTopic() const;
        std::string getAuthor() const;
        bool isLong() const;

        static std::vector<MathProblem> problemList(const std::string& filename);

    private:
        std::string question;
        std::string answer;
        std::string topic;
        std::string author;
        bool longFlag;
};

#endif