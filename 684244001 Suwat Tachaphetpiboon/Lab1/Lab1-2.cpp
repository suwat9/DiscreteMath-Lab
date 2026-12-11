#include <iostream>

namespace {

char tf(bool value) {
    return value ? 'T' : 'F';
}

bool implies(bool p, bool q) {
    return !p || q;
}

const char* classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && anyFalse) {
        return "contingency";
    }
    if (anyTrue) {
        return "tautology";
    }
    return "contradiction";
}

}  // namespace

int main() {
    std::cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | "
                 "NOT (p OR q) | (p AND q) -> r\n";
    std::cout << "------+---------+-------+--------------------+"
                 "--------------+-------------------\n";

    bool firstTrue = false;
    bool firstFalse = false;
    bool thirdTrue = false;
    bool thirdFalse = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                const bool pAndQ = p && q;
                const bool first = (p && q) || !r;
                const bool second = !(p || q);
                const bool third = implies(p && q, r);

                firstTrue = firstTrue || first;
                firstFalse = firstFalse || !first;
                thirdTrue = thirdTrue || third;
                thirdFalse = thirdFalse || !third;

                std::cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                          << "   " << tf(pAndQ) << "    | "
                          << "  " << tf(!r) << "   | "
                          << "        " << tf(first) << "          | "
                          << "     " << tf(second) << "        | "
                          << "        " << tf(third) << '\n';
            }
        }
    }

    std::cout << "\nClassification (all eight assignments):\n";
    std::cout << "  (p && q) || !r : "
              << classify(firstTrue, firstFalse) << '\n';
    std::cout << "  (p && q) -> r  : "
              << classify(thirdTrue, thirdFalse) << '\n';

    return 0;
}
