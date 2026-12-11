#include <iomanip>
#include <initializer_list>
#include <iostream>

namespace {

char tf(bool value) {
    return value ? 'T' : 'F';
}

bool implies(bool p, bool q) {
    return !p || q;
}

}  // namespace

int main() {
    constexpr int columnWidth = 8;
    const char* headings[] = {
        "p", "q", "!p", "!q", "AND", "OR", "XOR",
        "p->q", "p<->q", "NAND", "NOR"
    };

    for (const char* heading : headings) {
        std::cout << std::setw(columnWidth) << heading;
    }
    std::cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool values[] = {
                p,
                q,
                !p,
                !q,
                p && q,
                p || q,
                p != q,
                implies(p, q),
                p == q,
                !(p && q),
                !(p || q)
            };

            for (bool value : values) {
                std::cout << std::setw(columnWidth) << tf(value);
            }
            std::cout << '\n';
        }
    }

    return 0;
}
