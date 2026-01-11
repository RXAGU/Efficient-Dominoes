#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

#include "dominolinebuilder.h"

int main()
{
   const unsigned long int datasetSize = 9;

   const std::string filepath = "INSERT/PATH/TO/dominoes-test_data/example/example-input.txt";

   std::ifstream theInputStream(filepath);
   if (! theInputStream.good()) throw std::runtime_error("Cannot read from specified file.");

   DominoLineBuilder theDominoLine(datasetSize,theInputStream);

   while (theDominoLine.nextRight());

   theDominoLine.displayLine(std::cout);
}
//yo