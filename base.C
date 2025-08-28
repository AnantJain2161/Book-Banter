#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    string quotes;
    string genre;
    string status; // e.g., read, reading, will read

    string toCsvString() const {
        stringstream ss;
        ss << id << "," << title << "," << author << "," << genre << "," << quotes << "," << status;
        return ss.str();
    }
};

class BookManager {
private:
    string filename;
    string userFile = "users.csv";
    string currentUser;

public:
    BookManager(const string& user) : currentUser(user) {
        filename = currentUser + "_books.csv";
    }

    // not being used yet
    void addUser(const string& user) {
        ofstream fileOut(userFile, ios::app);
        if (fileOut.is_open()) {
            fileOut << user << endl;
            fileOut.close();
            cout << "User added successfully." << endl;
        } else {
            cout << "Error opening file." << endl;
        }
    }

    // choose user (Currently user has an ID, later we switch to names)
    void selectUser() {
        cout << "Enter User ID: ";
        cin >> currentUser;
        filename = currentUser + "_books.csv";
        cout << "User selected: " << currentUser << endl;
    }

    void addBook() {
        Book book;
        cout << "Enter Book ID: ";
        cin >> book.id;

        // Check if the ID already exists
        ifstream fileIn(filename);
        string line;
        while (getline(fileIn, line)) {
            stringstream ss(line);
            Book existingBook;
            ss >> existingBook.id >> existingBook.title >> existingBook.author >> existingBook.genre >> existingBook.quotes >> existingBook.status;
            if (existingBook.id == book.id) {
                cout << "Book with ID " << book.id << " already exists. Please choose a different ID." << endl;
                fileIn.close();
                return;
            }
        }
        fileIn.close();

        // Continue adding the book if the ID is unique
        cout << "Enter Title: ";
        cin.ignore();
        getline(cin, book.title);
        cout << "Enter Author: ";
        getline(cin, book.author);
        cout << "Enter Genre: ";
        getline(cin, book.genre);
        cout << "Enter Quotes: ";
        getline(cin, book.quotes);
        cout << "Enter Status (Read, Reading, Will Read): ";
        cin >> book.status;

        ofstream fileOut(filename, ios::app);
        if (fileOut.is_open()) {
            fileOut << book.toCsvString() << endl;
            fileOut.close();
            cout << "Book added successfully." << endl;
        } else {
            cout << "Error opening file." << endl;
        }
    }

    void searchBook() {
        int bookId;
        cout << "Enter Book ID to search: ";
        cin >> bookId;

        ifstream fileIn(filename);
        string line;
        bool found = false;
        while (getline(fileIn, line)) {
            stringstream ss(line);
            Book book;
            ss >> book.id >> book.title >> book.author >> book.genre >> book.quotes >> book.status;
            if (book.id == bookId) {
                cout << "Book found: " << line << endl;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Book with ID " << bookId << " not found." << endl;
        }
        fileIn.close();
    }

    void updateBook() {
        int bookId;
        cout << "Enter Book ID to update: ";
        cin >> bookId;

        ifstream fileIn(filename);
        ofstream tempFile("temp.csv", ios::out);
        string line;
        bool found = false;
        while (getline(fileIn, line)) {
            stringstream ss(line);
            Book book;
            ss >> book.id >> book.title >> book.author >>book.genre >> book.quotes >> book.status;
            if (book.id == bookId) {
                Book updatedBook;
                updatedBook.id = book.id;
                cout << "Enter Updated Title: ";
                cin.ignore();
                getline(cin, updatedBook.title);
                cout << "Enter Updated Author: ";
                getline(cin, updatedBook.author);
                 cout << "Enter Updated Genre: ";
                getline(cin, updatedBook.genre);
                cout << "Enter Updated Quotes: ";
                getline(cin, updatedBook.quotes);
                cout << "Enter Updated Status (Read, Reading, Will Read): ";
                cin >> updatedBook.status;
                tempFile << updatedBook.toCsvString() << endl;
                found = true;
                break;
            } else {
                tempFile << line << endl;
            }
        }
        fileIn.close();
        tempFile.close();
        remove(filename.c_str());
        rename("temp.csv", filename.c_str());
        if (found) {
            cout << "Book updated successfully." << endl;
        } else {
            cout << "Book with ID " << bookId << " not found." << endl;
        }
    }

    void deleteBook() {
        int bookId;
        cout << "Enter Book ID to delete: ";
        cin >> bookId;

        ifstream fileIn(filename);
        ofstream tempFile("temp.csv", ios::out);
        string line;
        bool found = false;
        while (getline(fileIn, line)) {
            stringstream ss(line);
            Book book;
            ss >> book.id >> book.title >> book.author >> book.genre >> book.quotes >> book.status;
            if (book.id == bookId) {
                found = true;
            } else {
                tempFile << line << endl;
            }
        }
        fileIn.close();
        tempFile.close();
        remove(filename.c_str());
        rename("temp.csv", filename.c_str());
        if (found) {
            cout << "Book deleted successfully." << endl;
        } else {
            cout << "Book with ID " << bookId << " not found." << endl;
        }
    }

    void showBooks() {
        ifstream fileIn(filename);
        string line;

        // Print table header
        cout << left << setw(10) << "ID" << setw(25) << "Title" << setw(30) << "Author" << setw(20) << "Genre" << setw(40) << "Quotes" << setw(15) << "Status" << endl;
        cout << setfill('-') << setw(140) << "-" << setfill(' ') << endl; // Separator line

        // Print each book's details in a formatted table
        while (getline(fileIn, line)) {
            stringstream ss(line);
            Book book;
            ss >> book.id;
            ss.ignore(); // Ignore the comma
            getline(ss, book.title, ',');
            getline(ss, book.author, ',');
            getline(ss, book.genre, ',');
            getline(ss, book.quotes, ',');
            getline(ss, book.status);

            cout << left << setw(10) << book.id << setw(25) << book.title << setw(30) << book.author << setw(20) << book.genre << setw(40) << book.quotes << setw(15) << book.status << endl;
            cout << setfill('-') << setw(140) << "-" << setfill(' ') << endl; // Separator line
        }
        fileIn.close();
    }
};

void showMenu() {
    cout << "" << endl;
    cout << "S.no    Functions         Description" << endl;
    cout << "1       Add Book          Insert new Book" << endl;
    cout << "2       Search Book       Search Book by ID" << endl;
    cout << "3       Update Book       Update Book Record" << endl;
    cout << "4       Delete Book       Delete Book by ID" << endl;
    cout << "5       Show Book         Show All Books" << endl;
    cout << "6       Exit              Exit the Program"<< endl;
    cout << "" << endl;
}

void showUserMenu() {
    cout << "" << endl;
    cout << "S.no    Functions               Description" << endl;
    cout << "1       Select / Add User       Select a user to manag or add a new user" << endl;
    cout << "2       Delete User             Delete a user and their books" << endl;
    cout << "3       Exit Program            Exit the program" << endl;
    cout << "" << endl;
}

void deleteUser() {
    int userID;
    std::cout << "Enter the User ID to delete: ";
    std::cin >> userID;

    std::string filename = std::to_string(userID) + "_books.csv";
    int status = std::remove(filename.c_str());
    if (status == 0) {
        std::cout << "User " << userID << " deleted successfully." << std::endl;
    } else {
        std::cerr << "Error deleting user. User " << userID << " doesnt exist" << std::endl;
        
    }
}


int main() {
    BookManager manager("default_user");
   int mainChoice;
    do {
        showUserMenu();
        cout << "Enter your choice: ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                manager.selectUser();
                int choice;
                do {
                    showMenu();
                    cout << "Enter your choice: ";
                    cin >> choice;

                    switch (choice) {
                        case 1:
                            manager.addBook();
                            break;
                        case 2:
                            manager.searchBook();
                            break;
                        case 3:
                            manager.updateBook();
                            break;
                        case 4:
                            manager.deleteBook();
                            break;
                        case 5:
                            manager.showBooks();
                            break;
                        case 6:
                            cout << "Going back to user selection..." << endl;
                            break;
                        default:
                            cout << "Invalid choice. Please try again." << endl;
                            break;
                    }
                } while (choice != 6);
                break;
            case 2:
                deleteUser();
                break;
            case 3:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (mainChoice != 3);

    return 0;
}