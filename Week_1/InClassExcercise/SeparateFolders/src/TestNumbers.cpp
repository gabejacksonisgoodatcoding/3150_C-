#include <iostream>
#include "ECNumbers.cpp"
#include "../inc/ECCalculator.h"

int main()
{
  // read in an integer n
  // your code here
  int readnumb;
  std::cin >> readnumb;



  // print out the square of it
  // your code here
  std::cout << ECnumbers::ECSquareN(readnumb) << std::endl;

  // print out 2n  
  // your code here
  std::cout << ECnumbers::ECDoubleN(readnumb) << std::endl;

  // print out 4 times of n by invoking ECCalculator's function
  // your code here
  
  std::cout << ECFourTimesN(readnumb)<< std::endl;
  return 0;
}
