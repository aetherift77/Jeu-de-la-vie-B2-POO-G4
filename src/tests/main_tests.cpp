#include "tests/TestsUnitaires.h"

int main() {
    TestsUnitaires::lancerTous();
    return TestsUnitaires::getNbEchecs() == 0 ? 0 : 1;
}
