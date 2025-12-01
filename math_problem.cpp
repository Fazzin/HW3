#include "math_problem.h"
#include <fstream>
#include <sstream>
#include <regex>
#include <stdexcept>
#include <iostream>

std::vector<std::string> split(std::string s, std::string del) {
    std::vector<std::string> v;
    int start = 0;
    for (int end = s.find(del, start); end != std::string::npos; end = s.find(del, start)) {
        v.push_back(s.substr(start, end - start));
        start = end + del.size();
    }
    v.push_back(s.substr(start));
    return v;
}

std::string FORMAT = "^([\\s\\S]*)\\\\answer\\{([\\s\\S]*)\\}[\\s\\S]*\\\\topic\\{(.*)\\}[\\s\\S]*\\\\author\\{(.*)\\}[\\s\\S]*\\\\isLong\\{(.*)\\}";

std::regex re(FORMAT);

MathProblem::MathProblem(const std::string& raw) {
    std::smatch match;
    if (!std::regex_search(raw, match, re) == true) {
        std::cerr << "Invalid problem: " << raw;
        throw std::runtime_error("Invalid problem");
    }
    question = match.str(1);
    answer = match.str(2);
    topic = match.str(3);
    author = match.str(4);

    std::string longStr = match.str(5);
    if (longStr == "true" || longStr == "True" || longStr == "True") {
        longFlag = true;
    } else {
        longFlag = false;
    }
}

std::string MathProblem::getQuestion() const {return question;}
std::string MathProblem::getAnswer() const {return answer;}
std::string MathProblem::getTopic() const {return topic;}
std::string MathProblem::getAuthor() const {return author;}
bool MathProblem::isLong() const {return longFlag;}


std::vector<MathProblem> MathProblem::problemList(const std::string& filename) {
    // Read problems from file
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening the problem list" << std::endl;
        throw std::runtime_error("Cannot open problem list");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string str = buffer.str();

    // Split into individual problems, throw out header at beginning
    std::vector<std::string> problemStrings = split(str, "\\item");
    problemStrings.erase(problemStrings.begin());

    // Convert strings to Problems
    std::vector<MathProblem> problems = {};
    for (const std::string& problemString : problemStrings) {
        MathProblem problem(problemString);
        problems.push_back(problem);
    }
    return problems;
}