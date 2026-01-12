#include "dominolinebuilder.h"

#include <utility> // std::move

Domino::Domino(std::string theBlueSymbol, std::string theRedSymbol)
{
    blueSymbol = std::move(theBlueSymbol);
    redSymbol = std::move(theRedSymbol);
}

DominoLineBuilder::DominoLineBuilder(unsigned long int totalNumberOfDominoes,
    std::istream& dominoInputData)
{
    disorderedDominoes.reserve(totalNumberOfDominoes);
    orderedLine.reserve(totalNumberOfDominoes);
    remainingByBlue.reserve(static_cast<size_t>(totalNumberOfDominoes));

    for (unsigned long int i = 0; i < totalNumberOfDominoes; ++i)
    {
        std::string aBlueSymbol, aRedSymbol;
        std::getline(dominoInputData, aBlueSymbol, ':');
        std::getline(dominoInputData, aRedSymbol, '\n');

        Domino d(aBlueSymbol, aRedSymbol);

        // Keep input order so we can still take the LAST domino as the first in the line.
        disorderedDominoes.push_back(d);

        // Index remaining dominoes by their blue symbol.
        // (Safe because each symbol appears exactly once as blue in this dataset.)
        remainingByBlue.emplace(d.blueSymbol, d);
    }
}

bool DominoLineBuilder::nextRight()
{
    // First domino: last from input stream 
    if (orderedLine.empty())
    {
        if (disorderedDominoes.empty())
        {
            return false;
        }

        Domino first = disorderedDominoes.back();
        disorderedDominoes.pop_back();

        orderedLine.push_back(first);

        // Remove so it cannot be reused.
        remainingByBlue.erase(first.blueSymbol);

        return true;
    }

    // Need a domino whose BLUE matches the current right RED.
    const std::string& requiredBlue = orderedLine.back().redSymbol;

    auto it = remainingByBlue.find(requiredBlue);
    if (it == remainingByBlue.end())
    {
        return false;
    }

    orderedLine.push_back(it->second);

    // Remove so it cannot be reused.
    remainingByBlue.erase(it);

    return true;
}

void DominoLineBuilder::displayLine(std::ostream& outputStream)
{
    for (const Domino& eachDomino : orderedLine)
    {
        outputStream << eachDomino.blueSymbol << ':' << eachDomino.redSymbol << ' ';
    }
}
