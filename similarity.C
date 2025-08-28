#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>

struct Book {
    std::string title;
    std::string author;
    std::string genre;
};


bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();  // Check if the file is open and ready for I/O operations
}

std::vector<Book> readFile(const std::string& filename) {
    std::vector<Book> readingList;

    // Check if the file exists
    if (!fileExists(filename)) {
        return readingList;  // Return empty list
    }

    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 3) {
            Book book;
            book.title = tokens[1];
            book.author = tokens[2];
            book.genre = tokens[3];
            readingList.push_back(book);
        }
    }

    file.close();
    return readingList;
}

double calculateSimilarityScore(const std::vector<Book>& readingList1, const std::vector<Book>& readingList2) {
    double score = 0.0;
    std::unordered_map<std::string, int> bookCount1, bookCount2;
    std::unordered_map<std::string, int> authorCount1, authorCount2;
    std::unordered_map<std::string, int> genreCount1, genreCount2;

    // Calculate book counts
    for (const Book& book : readingList1) {
        bookCount1[book.title]++;
    }
    for (const Book& book : readingList2) {
        bookCount2[book.title]++;
    }

    // Calculate author counts
    for (const Book& book : readingList1) {
        authorCount1[book.author]++;
    }
    for (const Book& book : readingList2) {
        authorCount2[book.author]++;
    }

    // Calculate genre counts
    for (const Book& book : readingList1) {
        genreCount1[book.genre]++;
    }
    for (const Book& book : readingList2) {
        genreCount2[book.genre]++;
    }

    double bookScore = 0.0, authorScore = 0.0, genreScore = 0.0;

    // Calculate score based on common books
    for (const auto& pair : bookCount2) {
        if (bookCount1[pair.first] > 0) {
            bookScore += std::min(bookCount1[pair.first], pair.second);
        }
    }
    bookScore = bookScore / std::sqrt(readingList1.size() * readingList2.size());

    // Calculate score based on common authors
    for (const auto& pair : authorCount2) {
        if (authorCount1[pair.first] > 0) {
            authorScore += std::min(authorCount1[pair.first], pair.second);
        }
    }
    authorScore = authorScore / std::sqrt(readingList1.size() * readingList2.size());

    // Calculate score based on common genres
    for (const auto& pair : genreCount2) {
        if (genreCount1[pair.first] > 0) {
            genreScore += std::min(genreCount1[pair.first], pair.second);
        }
    }
    genreScore = genreScore / std::sqrt(readingList1.size() * readingList2.size());

    // Calculate final score with weights
    score = 0.4 * bookScore + 0.3 * authorScore + 0.3 * genreScore;

    return score * 100;
}

int main() {
    int userID1, userID2;
    std::cout << "Find reading taste similarity between 2 BookBanter users: " << std::endl;
    std::cout << "Enter User ID for user 1: ";
    std::cin >> userID1;
    std::cout << "Enter User ID for user 1: ";
    std::cin >> userID2;

    std::string filename1 = std::to_string(userID1) + "_books.csv";
    std::string filename2 = std::to_string(userID2) + "_books.csv";

    std::vector<Book> user1ReadingList = readFile(filename1);
    std::vector<Book> user2ReadingList = readFile(filename2);

    if (user1ReadingList.empty() || user2ReadingList.empty()) {
        std::cout << "User doesn't exist." << std::endl;
        
        return 0;  // Terminate the program
    }

    std::cout << "Similarity score between user" << userID1 << " and user" << userID2 << ": "
              << calculateSimilarityScore(user1ReadingList, user2ReadingList) << std::endl;

    return 0;
}