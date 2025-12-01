#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <vector>
#include "math_problem.h"

std::string BANK = "math_problems.tex";
std::string FILENAME = "math_fancy_test.tex";
std::string TEX_HEADER = "fancy_tex_header.tex";
std::string CONTENT_HEADER = "fancy_content_header.tex";

std::string CLASS = "Arithmetic";
std::string TERM = "Fall 2025";
std::string EXAM = "925";
std::string TIME = "Day";
std::string TITLE = "Final Exam";
std::string FORM = "A";

int NUM_PROBLEMS = 10;

int main() {
    std::vector<MathProblem> bank = MathProblem::problemList(BANK);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> longDist(3, 4);
    int longTarget = longDist(gen);

    std::vector<MathProblem> test;

    while (true) {
        std::shuffle(bank.begin(), bank.end(), gen);
        std::map<std::string,int> authorCount;
        std::map<std::string,int> topicCount;
        int longCount = 0;
        test.clear();

        for (const MathProblem& p : bank) {
            if ((int)test.size() == NUM_PROBLEMS) break;

            std::string a = p.getAuthor();
            std::string t = p.getTopic();
            bool isLong = p.isLong();

            int newAuthorCount = authorCount[a] + 1;
            int newTopicCount = topicCount[t] + 1;
            int newLongCount = longCount + (isLong ? 1 : 0);

            if (newAuthorCount > 2) continue;
            if (newTopicCount > 2) continue;
            if (newLongCount > longTarget) continue;

            test.push_back(p);
            authorCount[a] = newAuthorCount;
            topicCount[t] = newTopicCount;
            longCount = newLongCount;
        }

        if ((int)test.size() != NUM_PROBLEMS) {
            continue; 
        }

        bool ok = true;

        std::set<std::string> allAuthors, allTopics;
        for (const MathProblem& p : bank) {
            allAuthors.insert(p.getAuthor());
            allTopics.insert(p.getTopic());
        }

        for (const std::string& a : allAuthors) {
            if (authorCount[a] < 1 || authorCount[a] > 2) {
                ok = false; break;
            }
        }
        if (!ok) continue;

        for (const std::string& t : allTopics) {
            if (topicCount[t] < 1 || topicCount[t] > 2) {
                ok = false; break;
            }
        }
        if (!ok) continue;

        if (longCount != longTarget) {
            continue;
        }
        break;
    }
    
    std::sort(test.begin(), test.end(), [](const MathProblem& a, const MathProblem& b) {
        return !a.isLong() && b.isLong();
    });

    std::ofstream out(FILENAME);
    if (!out.is_open()) {
        std::cerr << "Could not open " << FILENAME << "\n";
        return 1;
    }

    out << "\\input{" << TEX_HEADER << "}\n";
    out << "\\newcommand{\\class}{"      << CLASS       << "}\n";
    out << "\\newcommand{\\term}{"       << TERM        << "}\n";
    out << "\\newcommand{\\examno}{"     << EXAM        << "}\n";
    out << "\\newcommand{\\dayeve}{"     << TIME        << "}\n";
    out << "\\newcommand{\\formletter}{" << FORM        << "}\n";
    out << "\\newcommand{\\numproblems}{" << NUM_PROBLEMS << "}\n";
    out << "\\newcommand{\\testtitle}{"  << TITLE       << "}\n";
    out << "\\input{" << CONTENT_HEADER << "}\n\n";

    int problemNumber = 1;
    for (const MathProblem& p : test) {
        if (p.isLong()) {
            out << "\\pagebreak\n\n";
        } else {
            if (problemNumber % 2 == 1) {
                out << "\\pagebreak\n\n";
            } else {
                out << "\\vspace{350pt}\n\n";
            }
        }

        out << "\\item\\begin{tabular}[t]{p{5in} p{.3in} p{.8in}}\n";
        out << p.getQuestion();
        out << "& & \\arabic{enumi}.\\hrulefill\n\\end{tabular}\n";

        ++problemNumber;
    }

    out << "\\end{enumerate}\n\\end{document}\n";
    return 0;
}