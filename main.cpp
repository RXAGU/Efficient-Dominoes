#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <stdexcept>
#include <sstream>
#include <vector>

#include "dominolinebuilder.h"

using std::chrono::steady_clock;
using std::chrono::microseconds;
using std::chrono::duration_cast;

struct TestResults
{
    std::string datasetFile;
    unsigned long int datasetSize;

    microseconds constructorTime;
    microseconds nextRightTotalTime;
    unsigned long long nextRightCalls;
    microseconds displayLineTime;
    microseconds endToEndTime;

    void display(std::ostream& out) const
    {
        out << "Dataset: " << datasetFile << " (n=" << datasetSize << ")\n";
        out << "  Constructor:   " << constructorTime.count() << " us\n";
        out << "  nextRight():   " << nextRightTotalTime.count() << " us"
            << "  (calls: " << nextRightCalls << ")\n";
        out << "  displayLine(): " << displayLineTime.count() << " us\n";
        out << "  End-to-end:    " << endToEndTime.count() << " us\n\n";
    }

    static void outputCSVheader(std::ostream& out)
    {
        out << "Dataset File,n,Constructor Time (us),nextRight Total Time (us),nextRight Calls,displayLine Time (us),End-to-end Time (us)\n";
    }

    void outputCSVline(std::ostream& out) const
    {
        out << datasetFile << ","
            << datasetSize << ","
            << constructorTime.count() << ","
            << nextRightTotalTime.count() << ","
            << nextRightCalls << ","
            << displayLineTime.count() << ","
            << endToEndTime.count() << "\n";
    }
};

class TestRun_DominoLineBuilder
{
private:
    unsigned long int datasetSize;
    std::string filepath;

public:
    TestRun_DominoLineBuilder(unsigned long int n, std::string file)
        : datasetSize(n), filepath(std::move(file)) {
    }

    TestResults runTest()
    {
        TestResults results;
        results.datasetFile = filepath;
        results.datasetSize = datasetSize;

        // Open file fresh for this test run
        std::ifstream theInputStream(filepath);
        if (!theInputStream.good())
            throw std::runtime_error("Cannot read from file: " + filepath);

        // -------- End-to-end start --------
        steady_clock::time_point endToEndStart = steady_clock::now();

        // -------- Constructor timing --------
        steady_clock::time_point ctorStart = steady_clock::now();
        DominoLineBuilder theDominoLine(datasetSize, theInputStream);
        steady_clock::time_point ctorEnd = steady_clock::now();

        // -------- nextRight timing (total) --------
        unsigned long long calls = 0;
        steady_clock::time_point nextStart = steady_clock::now();
        while (theDominoLine.nextRight())
        {
            ++calls;
        }
        steady_clock::time_point nextEnd = steady_clock::now();

        // -------- displayLine timing --------
        // Use a stringstream so console output doesn't dominate timings
        std::ostringstream sink;
        steady_clock::time_point dispStart = steady_clock::now();
        theDominoLine.displayLine(sink);
        steady_clock::time_point dispEnd = steady_clock::now();

        // -------- End-to-end end --------
        steady_clock::time_point endToEndEnd = steady_clock::now();

        // Store timings
        results.constructorTime = duration_cast<microseconds>(ctorEnd - ctorStart);
        results.nextRightTotalTime = duration_cast<microseconds>(nextEnd - nextStart);
        results.nextRightCalls = calls;
        results.displayLineTime = duration_cast<microseconds>(dispEnd - dispStart);
        results.endToEndTime = duration_cast<microseconds>(endToEndEnd - endToEndStart);

        // Dummy output to ensure work isn't optimised away
        outputDummy(sink.str());

        return results;
    }

private:
    void outputDummy(const std::string& builtLine)
    {
        // Writes the built domino line to a file (small overhead, done once per test)
        std::ofstream dummy("dummy_output.txt", std::ios::app);
        dummy << "----- " << filepath << " (n=" << datasetSize << ") -----\n";
        dummy << builtLine << "\n";
    }
};

int main()
{
    try
    {
        // Choose dataset sizes + matching files you have
        struct DatasetSpec { unsigned long n; const char* file; };

        DatasetSpec datasets[] =
        { { 10,   "10-input.txt"   },
            { 20,     "20-input.txt"     },
            { 50,     "50-input.txt"     },
            { 100,    "100-input.txt"    },
            { 300,    "300-input.txt"    },
            { 500,    "500-input.txt"    },
            { 1000,   "1000-input.txt"   },
            { 2000,   "2000-input.txt"   },
            { 5000, "5000-input.txt"  },
            { 30000,   "30000-input.txt"   },
            { 100000,   "100000-input.txt"   }
        };



        const int numDatasets = sizeof(datasets) / sizeof(datasets[0]);

        std::ofstream resultsFile("timing_test_results.csv");
        if (!resultsFile.good())
            throw std::runtime_error("Cannot open timing_test_results.csv for writing.");

        TestResults::outputCSVheader(resultsFile);

        for (int i = 0; i < numDatasets; ++i)
        {
            TestResults results = TestRun_DominoLineBuilder(datasets[i].n, datasets[i].file).runTest();
            results.display(std::cout);
            results.outputCSVline(resultsFile);
        }

        resultsFile.close();
        std::cout << "CSV written to: timing_test_results.csv\n";
        std::cout << "Dummy output written to: dummy_output.txt\n";
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
 