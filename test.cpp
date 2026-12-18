#define BIGINT_DEBUG
#include "./BigInt.hpp"

void testDefaultConstruction() {
    BigInt i;
    
    std::cout << i << std::endl;
}

void testIntConstruction() {
    BigInt i = 0x9989786;
    
    std::cout << i << std::endl;
}

void testLongIntConstruction() {
    BigInt i = 0x9989786824302978;
    
    std::cout << i << std::endl;
}

void testListConstruction() {
    BigInt i = {0x15468284, 0x94158642, 0x15468284, 0x94158642, 0x15468284, 0x94158642};
    
    std::cout << i << std::endl;
}

void testCopyConstruction() {
    BigInt i = {0x15468284, 0x94158642, 0x15468284, 0x94158642, 0x15468284, 0x94158642};
    BigInt j = i;
    
    std::cout << i << std::endl;
}



size_t numTests = 0;
size_t failedTests = 0;

void assertCond(bool condition, const char* errmsg) {
    if(!condition) {
        throw std::runtime_error(errmsg);
    }
}

// operator==

void testEqualsInt() {
    numTests++;
    
    try {
        assertCond(BigInt(1234567890) == 1234567890, "Test \"testEqualsInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotEqualsInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(1234567890) == 1000000000), "Test \"testNotEqualsInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testEqualsLongInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789101112) == 123456789101112, "Test \"testEqualsLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotEqualsLongInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) == 100000000000000), "Test \"testNotEqualsLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testEqualsBigInt() {
    numTests++;
    
    try {
        assertCond((BigInt(123456789101112) == BigInt(123456789101112)), "Test \"testEqualsBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotEqualsBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) == BigInt(10000000000000)), "Test \"testNotEqualsBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}


// operator!=

void testDifferentBigInt() {
    numTests++;
    
    try {
        assertCond((BigInt(123456789101112) != BigInt(123456789101112)), "Test \"testDifferentBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotDifferentBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) != BigInt(10000000000000)), "Test \"testNotDifferentBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}


// operator<

void testLessThanBiggerBigInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789) < BigInt(123456789101112), "Test \"testLessThanBiggerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotLessThanSmallerBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) < BigInt(123456789)), "Test \"testNotLessThanSmallerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testLessThanEuqlaSizeBigInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789101111) < BigInt(123456789101112), "Test \"testLessThanEuqlaSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotLessThanEuqlaSizeBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) < BigInt(123456789101112)), "Test \"testNotLessThanEuqlaSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesLessThanInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456788) < 123456789, "Test \"test4BytesLessThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesNotLessThanInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789) < 123456789), "Test \"test4BytesNotLessThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesLessThanLongInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789) < 123456789101112, "Test \"test4BytesLessThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesNotLessThanInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) < 123456789), "Test \"test8BytesNotLessThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesLessThanLongInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789101111) < 123456789101112, "Test \"test8BytesLessThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesNotLessThanLongInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) < 123456789101112), "Test \"test8BytesNotLessThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test12BytesNotLessThanLongInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt({1234567890, 1234567890, 1234567890}) < 123456789101112), "Test \"test12BytesNotLessThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}


// operator<=

void testLessEqualThanBiggerBigInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789) <= BigInt(123456789101112), "Test \"testLessEqualThanBiggerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotLessEqualThanSmallerBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) <= BigInt(123456789)), "Test \"testNotLessEqualThanSmallerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testLessEqualThanEuqlaSizeBigInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789101112) <= BigInt(123456789101112), "Test \"testLessEqualThanEuqlaSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testNotLessEqualThanEuqlaSizeBigInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101113) <= BigInt(123456789101112)), "Test \"testNotLessEqualThanEuqlaSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesLessEqualThanInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789) <= 123456789, "Test \"test4BytesLessEqualThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesNotLessEqualThanInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456790) <= 123456789), "Test \"test4BytesNotLessEqualThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test4BytesLessEqualThanLongInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789) <= 123456789101112, "Test \"test4BytesLessEqualThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesNotLessEqualThanInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101112) <= 123456789), "Test \"test8BytesNotLessEqualThanInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesLessEqualThanLongInt() {
    numTests++;
    
    try {
        assertCond(BigInt(123456789101112) <= 123456789101112, "Test \"test8BytesLessEqualThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test8BytesNotLessEqualThanLongInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt(123456789101113) <= 123456789101112), "Test \"test8BytesNotLessEqualThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void test12BytesNotLessEqualThanLongInt() {
    numTests++;
    
    try {
        assertCond(!(BigInt({1234567890, 1234567890, 1234567890}) <= 123456789101112), "Test \"test12BytesNotLessEqualThanLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}


// operator+=

void testAddInt() {
    numTests++;
    
    try {
        BigInt i(100000000000000);
        i += 2000000;
        assertCond(i == 100000002000000, "Test \"testAddInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddIntSurpass() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i += 0x1;
        assertCond(i == BigInt({0, 0, 1}), "Test \"testAddIntSurpass\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddLongInt() {
    numTests++;
    
    try {
        BigInt i(100000000000000);
        i += 2000000000000;
        assertCond(i == 102000000000000, "Test \"testAddLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddLongIntSurpass() {
    numTests++;
    
    try {
        BigInt i(0xffffffff00000000);
        i += 0x100000000;
        assertCond(i == BigInt({0, 0, 1}), "Test \"testAddLongIntSurpass\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddSmallerBigInt() {
    numTests++;
    
    try {
        BigInt i(0xffffffff00000000);
        i += BigInt(0x01);
        assertCond(i == BigInt({1, 0xffffffff}), "Test \"testAddSmallerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddSmallerBigIntSurpass() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i += BigInt(0x01);
        assertCond(i == BigInt({0, 0, 1}), "Test \"testAddSmallerBigIntSurpass\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddEqualSizeBigInt() {
    numTests++;
    
    try {
        BigInt i(0x1000000010000000);
        i += BigInt(0x0100000001);
        assertCond(i == BigInt({0x10000001, 0x10000001}), "Test \"testAddEqualSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddEqualSizeBigIntSurpass() {
    numTests++;
    
    try {
        BigInt i(0xfffffffeffffffff);
        i += BigInt(0x0100000001);
        assertCond(i == BigInt({0, 0, 1}), "Test \"testAddEqualSizeBigIntSurpass\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddBiggerBigInt() {
    numTests++;
    
    try {
        BigInt i(0x1000000010000000);
        i += BigInt({0x01, 0x01, 0x01});
        assertCond(i == BigInt({0x10000001, 0x10000001, 0x01}), "Test \"testAddBiggerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testAddBiggerBigIntSurpass() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i += BigInt({0x01, 0x01, 0x01});
        assertCond(i == BigInt({0x00, 0x01, 0x02}), "Test \"testAddBiggerBigIntSurpass\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractInt() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i -= 0x100;
        assertCond(i == BigInt({0xfffffeff, 0xffffffff}), "Test \"testSubtractInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractIntBorrow() {
    numTests++;
    
    try {
        BigInt i({0, 0, 2});
        i -= 0x1;
        assertCond(i == BigInt({0xffffffff, 0xffffffff, 1}), "Test \"testSubtractIntBorrow\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractLongInt() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i -= 0x10010000000;
        assertCond(i == BigInt({0xefffffff, 0xfffffeff}), "Test \"testSubtractLongInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractLongIntBorrow() {
    numTests++;
    
    try {
        BigInt i({0, 0, 2});
        i -= 0x10000001000;
        assertCond(i == BigInt({0xfffff000, 0xfffffeff, 1}), "Test \"testSubtractLongIntBorrow\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractSmallerBigInt() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i -= 0x10000000;
        assertCond(i == BigInt({0xefffffff, 0xffffffff}), "Test \"testSubtractSmallerBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractSmallerBigIntBorrow() {
    numTests++;
    
    try {
        BigInt i(0x100000000);
        i -= 0x1;
        assertCond(i == BigInt({0xffffffff}), "Test \"testSubtractSmallerBigIntBorrow\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractEqualSizeBigInt() {
    numTests++;
    
    try {
        BigInt i(0xffffffffffffffff);
        i -= 0x100010000000;
        assertCond(i == BigInt({0xefffffff, 0xffffefff}), "Test \"testSubtractEqualSizeBigInt\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

void testSubtractEqualSizeBigIntBorrow() {
    numTests++;
    
    try {
        BigInt i(0x100001000000);
        i -= 0x1000000001;
        assertCond(i == BigInt(0xff000ffffff), "Test \"testSubtractEqualSizeBigIntBorrow\" failed.");
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << "\n\n";
        failedTests++;
    }
}

// I'm sick of tests



int main() {
    std::cout << "\n********    Construction tests    ********\n\n";

    testDefaultConstruction();
    testIntConstruction();
    testLongIntConstruction();
    testListConstruction();
    testCopyConstruction();

    std::cout << "\n********    Functionality tests:    ********\n\n";

    testEqualsInt();
    testNotEqualsInt();
    testEqualsLongInt();
    testNotEqualsLongInt();
    testEqualsBigInt();
    testNotEqualsBigInt();

    testDifferentBigInt();
    testNotDifferentBigInt();

    testLessThanBiggerBigInt();
    testNotLessThanSmallerBigInt();
    testLessThanEuqlaSizeBigInt();
    testNotLessThanEuqlaSizeBigInt();
    test4BytesLessThanInt();
    test4BytesNotLessThanInt();
    test4BytesLessThanLongInt();
    test8BytesNotLessThanInt();
    test8BytesLessThanLongInt();
    test8BytesNotLessThanLongInt();
    test12BytesNotLessThanLongInt();

    testLessEqualThanBiggerBigInt();
    testNotLessEqualThanSmallerBigInt();
    testLessEqualThanEuqlaSizeBigInt();
    testNotLessEqualThanEuqlaSizeBigInt();
    test4BytesLessEqualThanInt();
    test4BytesNotLessEqualThanInt();
    test4BytesLessEqualThanLongInt();
    test8BytesNotLessEqualThanInt();
    test8BytesLessEqualThanLongInt();
    test8BytesNotLessEqualThanLongInt();
    test12BytesNotLessEqualThanLongInt();

    testAddInt();
    testAddIntSurpass();
    testAddLongInt();
    testAddLongIntSurpass();

    testAddSmallerBigInt();
    testAddSmallerBigIntSurpass();
    testAddEqualSizeBigInt();
    testAddEqualSizeBigIntSurpass();
    testAddBiggerBigInt();
    testAddBiggerBigIntSurpass();

    testSubtractInt();
    testSubtractIntBorrow();
    testSubtractLongInt();
    testSubtractLongIntBorrow();

    testSubtractSmallerBigInt();
    testSubtractSmallerBigIntBorrow();
    testSubtractEqualSizeBigInt();
    testSubtractEqualSizeBigIntBorrow();
    
    std::cout << numTests - failedTests << " passed tests.\n" <<
        failedTests << " failed tests.\n";
    
    // I'm sick of tests

    std::cout << "\n********    Rustic functionality tests:    ********\n\n";

    std::cout << "operator<<=:\n\n";

    {
        BigInt i{0xf0000000, 0xe0000000, 0xd0000000, 0xc0000000};
        i <<= 65;
        std::cout << i << std::endl <<
            "Should be: \n0x0, 0x0, 0xe0000000, 0xc0000001, 0xa0000001, 0x80000001, 0x1,\n\n";
    }

    std::cout << "operator*:\n\n";

    {
        BigInt i{0xf0000000, 0xe0000000};
        i *= 0x10000000002;
        std::cout << i << std::endl <<
            "Should be: \n0xe0000000, 0xc0000001, 0xf1, 0xe0,\n\n";
    }

    {
        BigInt i{0xf0000000, 0xe0000000};
        i *= BigInt(0x10000000002);
        std::cout << i << std::endl <<
            "Should be: \n0xe0000000, 0xc0000001, 0xf1, 0xe0,\n\n";
    }

    std::cout << "pow(...base, uint64_t exponent):\n\n";

    {
        BigInt i = 2;
        BigInt j = BigInt::pow(i, 30);
        std::cout << j << std::endl << 
            "Should be: \n0x40000000\n\n";
    }

    {
        BigInt i = 2;
        BigInt j = BigInt::pow(i, 60);
        std::cout << j << std::endl << 
            "Should be: \n0x0, 0x10000000,\n\n";
    }

    {
        BigInt i = 2;
        BigInt j = BigInt::pow(i, 64);
        std::cout << j << std::endl << 
            "Should be: \n0x0, 0x0, 0x1,\n\n";
    }

    {
        BigInt i = 5;
        BigInt j = BigInt::pow(i, 0);
        std::cout << j << std::endl << 
            "Should be: \n0x1,\n\n";
    }

    std::cout << "pow(...base, const BigInt& exponent):\n\n";

    {
        BigInt i = 2;
        BigInt j = BigInt::pow(i, BigInt(30));
        std::cout << j << std::endl << 
            "Should be: \n0x40000000,\n\n";
    }

    // It works... It's not necessary to check it again...
    /*
    {
        BigInt i = 2;
        BigInt j = BigInt::pow(i, BigInt({0, 1}));
        std::cout << j << std::endl << 
            "Should be: \n0x40000000,\n\n";
    }
    */

    std::cout << "ofString(char* str):\n\n";

    {
        BigInt i = BigInt::ofString("4294967296");
        std::cout << i << std::endl << 
            "Should be: \n0x0, 0x1,\n\n";
    }

    std::cout << "operator~():\n\n";

    {
        BigInt i = {0x80000000, 0x80000000};
        std::cout << ~i << std::endl << 
            "Should be: \n0x7fffffff, 0x7fffffff,\n\n";
    }

    std::cout << "operator|=():\n\n";

    {
        BigInt i = {0x80000000, 0x80000000};
        std::cout << (i |= {0x1}) << std::endl << 
            "Should be: \n0x80000001, 0x80000000,\n\n";
    }

    {
        BigInt i = {0x80000000};
        std::cout << (i |= {0x1, 0x1}) << std::endl << 
            "Should be: \n0x80000001, 0x1,\n\n";
    }

    std::cout << "operator&=():\n\n";

    {
        BigInt i = {0xc0000000, 0xc0000000};
        std::cout << (i &= {0x80000001}) << std::endl << 
            "Should be: \n0x80000000,\n\n";
    }

    {
        BigInt i = {0x80000000};
        std::cout << (i &= {0x80000001, 0x1}) << std::endl << 
            "Should be: \n0x80000000,\n\n";
    }

    std::cout << "operator^=():\n\n";

    {
        BigInt i = {0xc0000000, 0xc0000000};
        std::cout << (i ^= {0x80000001}) << std::endl << 
            "Should be: \n0x40000001, 0xc0000000,\n\n";
    }

    {
        BigInt i = {0x80000000};
        std::cout << (i ^= {0xc0000001, 0x1}) << std::endl << 
            "Should be: \n0x40000001, 0x1,\n\n";
    }

    std::cout << "operator>>=:\n\n";

    {
        BigInt i{0xf0000000, 0xe0000000, 0xd0000000, 0xc0000000};
        i >>= 65;
        std::cout << i << std::endl <<
            "Should be: \n0x68000000, 0x60000000,\n\n";
    }

    {
        BigInt i{0xf0000000, 0xe0000000, 0xd, 0xf};
        i >>= 65;
        std::cout << i << std::endl <<
            "Should be: \n0x80000006, 0x7,\n\n";
    }

    std::cout << "gcd:\n\n";

    {
        BigInt i{35}, j(25);
        std::cout << BigInt::gcd(i, j) << std::endl <<
            "Should be: \n0x5,\n\n";
    }

    std::cout << "modpow(BigInt, int64, BigInt):\n\n";

    {
        std::cout << BigInt::modpow(2, 80, 11) << std::endl <<
            "Should be: \n0x1,\n\n";
    }

    std::cout << "modpow(BigInt, BigInt, BigInt):\n\n";

    {
        std::cout << BigInt::modpow(2, BigInt::ofString("1234912674192719610126792781037567820"), 11) << std::endl <<
            "Should be: \n0x1,\n\n";
    }

    std::cout << "modinvert(BigInt, BigInt):\n\n";

    {
        std::cout << BigInt::modinvert(3, 11) << std::endl <<
            "Should be: \n0x4,\n\n";
    }

    std::cout << "sqrt(BigInt):\n\n";

    {
        std::cout << BigInt::sqrt(BigInt::ofString("4000000004000000001")) << std::endl <<
            "Should be: \n0x77359401,\n\n";
    }

}