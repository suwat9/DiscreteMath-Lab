#include <functional>
#include <initializer_list>
#include <iostream>
#include <string>

namespace {

char tf(bool value) {
    return value ? 'T' : 'F';
}

bool implies(bool p, bool q) {
    return !p || q;
}

using Truth2 = std::function<bool(bool, bool)>;
using Truth3 = std::function<bool(bool, bool, bool)>;

bool verify2(const std::string& formula, const Truth2& lhs, const Truth2& rhs) {
    std::cout << "\n" << formula << '\n';
    std::cout << "p q | LHS RHS Equal\n";
    std::cout << "----+-----------+------\n";

    bool equivalent = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            const bool left = lhs(p, q);
            const bool right = rhs(p, q);
            const bool equal = (left == right);

            equivalent = equivalent && equal;
            std::cout << tf(p) << ' ' << tf(q) << " |  "
                      << tf(left) << "   " << tf(right) << "   "
                      << tf(equal) << '\n';
        }
    }

    std::cout << "Equivalent: " << tf(equivalent) << '\n';
    return equivalent;
}

bool verify3(const std::string& formula, const Truth3& lhs, const Truth3& rhs) {
    std::cout << "\n" << formula << '\n';
    std::cout << "p q r | LHS RHS Equal\n";
    std::cout << "------+-----------+------\n";

    bool equivalent = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                const bool left = lhs(p, q, r);
                const bool right = rhs(p, q, r);
                const bool equal = (left == right);

                equivalent = equivalent && equal;
                std::cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " |  "
                          << tf(left) << "   " << tf(right) << "   "
                          << tf(equal) << '\n';
            }
        }
    }

    std::cout << "Equivalent: " << tf(equivalent) << '\n';
    return equivalent;
}

}  // namespace

int main() {
    bool allEquivalent = true;

    allEquivalent =
        verify2("Identity: p AND T = p",
                [](bool p, bool) { return p && true; },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Identity: p OR F = p",
                [](bool p, bool) { return p || false; },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Domination: p OR T = T",
                [](bool p, bool) { return p || true; },
                [](bool, bool) { return true; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Domination: p AND F = F",
                [](bool p, bool) { return p && false; },
                [](bool, bool) { return false; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Idempotent: p AND p = p",
                [](bool p, bool) { return p && p; },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Idempotent: p OR p = p",
                [](bool p, bool) { return p || p; },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Double negation: NOT (NOT p) = p",
                [](bool p, bool) { return !!p; },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Commutative: p AND q = q AND p",
                [](bool p, bool q) { return p && q; },
                [](bool p, bool q) { return q && p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Commutative: p OR q = q OR p",
                [](bool p, bool q) { return p || q; },
                [](bool p, bool q) { return q || p; }) &&
        allEquivalent;

    allEquivalent =
        verify3("Associative: (p AND q) AND r = p AND (q AND r)",
                [](bool p, bool q, bool r) { return (p && q) && r; },
                [](bool p, bool q, bool r) { return p && (q && r); }) &&
        allEquivalent;

    allEquivalent =
        verify3("Associative: (p OR q) OR r = p OR (q OR r)",
                [](bool p, bool q, bool r) { return (p || q) || r; },
                [](bool p, bool q, bool r) { return p || (q || r); }) &&
        allEquivalent;

    allEquivalent =
        verify3("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
                [](bool p, bool q, bool r) { return p && (q || r); },
                [](bool p, bool q, bool r) {
                    return (p && q) || (p && r);
                }) &&
        allEquivalent;

    allEquivalent =
        verify3("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
                [](bool p, bool q, bool r) { return p || (q && r); },
                [](bool p, bool q, bool r) {
                    return (p || q) && (p || r);
                }) &&
        allEquivalent;

    allEquivalent =
        verify2("De Morgan: NOT (p AND q) = (NOT p) OR (NOT q)",
                [](bool p, bool q) { return !(p && q); },
                [](bool p, bool q) { return !p || !q; }) &&
        allEquivalent;

    allEquivalent =
        verify2("De Morgan: NOT (p OR q) = (NOT p) AND (NOT q)",
                [](bool p, bool q) { return !(p || q); },
                [](bool p, bool q) { return !p && !q; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Absorption: p OR (p AND q) = p",
                [](bool p, bool q) { return p || (p && q); },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Absorption: p AND (p OR q) = p",
                [](bool p, bool q) { return p && (p || q); },
                [](bool p, bool) { return p; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Negation: p OR (NOT p) = T",
                [](bool p, bool) { return p || !p; },
                [](bool, bool) { return true; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Negation: p AND (NOT p) = F",
                [](bool p, bool) { return p && !p; },
                [](bool, bool) { return false; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Implication: p -> q = (NOT p) OR q",
                [](bool p, bool q) { return implies(p, q); },
                [](bool p, bool q) { return !p || q; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Implication: NOT (p -> q) = p AND (NOT q)",
                [](bool p, bool q) { return !implies(p, q); },
                [](bool p, bool q) { return p && !q; }) &&
        allEquivalent;

    allEquivalent =
        verify2("Contraposition: p -> q = (NOT q) -> (NOT p)",
                [](bool p, bool q) { return implies(p, q); },
                [](bool p, bool q) { return implies(!q, !p); }) &&
        allEquivalent;

    allEquivalent =
        verify2("Biconditional: p <-> q = (p -> q) AND (q -> p)",
                [](bool p, bool q) { return p == q; },
                [](bool p, bool q) {
                    return implies(p, q) && implies(q, p);
                }) &&
        allEquivalent;

    allEquivalent =
        verify2("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
                [](bool p, bool q) { return p == q; },
                [](bool p, bool q) {
                    return (p && q) || (!p && !q);
                }) &&
        allEquivalent;

    allEquivalent =
        verify2("XOR: p XOR q = (p OR q) AND NOT (p AND q)",
                [](bool p, bool q) { return p != q; },
                [](bool p, bool q) {
                    return (p || q) && !(p && q);
                }) &&
        allEquivalent;

    allEquivalent =
        verify2("XOR: p XOR q = NOT (p <-> q)",
                [](bool p, bool q) { return p != q; },
                [](bool p, bool q) { return !(p == q); }) &&
        allEquivalent;

    std::cout << "\nAll equivalences verified: "
              << (allEquivalent ? "YES" : "NO") << '\n';
    return allEquivalent ? 0 : 1;
}
