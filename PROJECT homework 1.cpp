#include <iostream>
#include <fstream>
#include <iomanip>
#include <random>
#include <cstring>

// Structure with 4 fields
struct Record {
    int id;                 // integer identifier
    double value;           // floating-point value
    char name[20];          // fixed-length string
    bool active;            // boolean flag
};

// Generate random record
Record generateRandomRecord(int idx, std::mt19937& rng) {
    Record rec;
    rec.id = idx;

    std::uniform_real_distribution<double> distVal(-100.0, 100.0);
    rec.value = distVal(rng);

    // Random string from letters
    static const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::uniform_int_distribution<int> distLen(5, 15);
    int len = distLen(rng);
    std::uniform_int_distribution<int> distChar(0, sizeof(charset) - 2);
    for (int i = 0; i < len; ++i) {
        rec.name[i] = charset[distChar(rng)];
    }
    rec.name[len] = '\0';

    std::uniform_int_distribution<int> distBool(0, 1);
    rec.active = (distBool(rng) == 1);

    return rec;
}

// Print record to console
void printRecord(const Record& rec) {
    std::cout << std::setw(4) << rec.id
        << std::setw(12) << std::fixed << std::setprecision(2) << rec.value
        << std::setw(22) << rec.name
        << std::setw(8) << (rec.active ? "true" : "false")
        << std::endl;
}

int main() {
    const char* filename = "data.bin";
    const int numRecords = 10;

    // Random number generator
    std::random_device rd;
    std::mt19937 rng(rd());

    // 1. WRITE to binary file
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error: Cannot open file for writing!" << std::endl;
        return 1;
    }

    for (int i = 0; i < numRecords; ++i) {
        Record rec = generateRandomRecord(i, rng);
        outFile.write(reinterpret_cast<const char*>(&rec), sizeof(rec));
        if (!outFile) {
            std::cerr << "Error: Write failed!" << std::endl;
            return 1;
        }
    }
    outFile.close();

    // 2. GET FILE SIZE
    std::ifstream sizeFile(filename, std::ios::binary | std::ios::ate);
    if (!sizeFile) {
        std::cerr << "Error: Cannot open file to get size!" << std::endl;
        return 1;
    }
    std::streamsize fileSize = sizeFile.tellg();
    sizeFile.close();

    // 3. READ from binary file and DISPLAY
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error: Cannot open file for reading!" << std::endl;
        return 1;
    }

    std::cout << "Contents of \"" << filename << "\":" << std::endl;
    std::cout << std::left
        << std::setw(4) << "ID"
        << std::setw(12) << "Value"
        << std::setw(22) << "Name"
        << std::setw(8) << "Active"
        << std::endl;
    std::cout << std::string(46, '-') << std::endl;

    Record rec;
    int count = 0;
    while (inFile.read(reinterpret_cast<char*>(&rec), sizeof(rec))) {
        printRecord(rec);
        ++count;
    }
    inFile.close();

    if (count != numRecords) {
        std::cerr << "Warning: Read " << count << " records, expected " << numRecords << std::endl;
    }

    std::cout << "\nFile size: " << fileSize << " bytes" << std::endl;

    // Pause the console window (optional)
    std::cout << "\nPress Enter to exit...";
    std::cin.get();

    return 0;
}
