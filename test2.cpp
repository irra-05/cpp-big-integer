#include "BigInt.hpp"

int main() {
    std::cout << "handDivision(BigInt &d):\n\n";

    {
        BigInt i = 0xffffffffffffffff;
        std::cout << i << std::endl << 
            "Should be: \n18446744073709551615\n\n";
    }
}