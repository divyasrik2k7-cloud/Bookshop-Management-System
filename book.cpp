#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
#include<limits>
using namespace std;

class book {
public:
    string title, author, id, genre;
    float cost;
    int stock;
    
    book(string t, string a, string i, string g, float c, int s)
        : title(t), author(a), id(i), genre(g), cost(c), stock(s) {}

    book() : title(""), author(""), id(""), genre(""), cost(0.0f), stock(0) {}

    void display() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "ID: " << id << endl;
        cout << "Genre: " << genre << endl;
        cout << "Cost: $" << cost << endl;
        cout << "Stock: " << stock << endl;
    }
};

class bookshop {
private:
    vector<book> inventory;
    const string filename = "inventory.txt";

    void loadinventory() {
        ifstream file(filename);
        if (!file) return;

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string t, a, i, g;
            float c;
            int s;

            getline(ss, t, '|');
            getline(ss, a, '|');
            getline(ss, i, '|');
            getline(ss, g, '|');
            ss >> c;
            ss.ignore(); // Skip '|'
            ss >> s;

            inventory.emplace_back(t, a, i, g, c, s);
        }

        file.close();
    }

    void saveinventory() {
        ofstream file(filename);
        for (const auto& b : inventory) {
            file << b.title << '|'
                 << b.author << '|'
                 << b.id << '|'
                 << b.genre << '|'
                 << b.cost << '|'
                 << b.stock << '\n';
        }
        file.close();
    }

public:
    bookshop() {
        loadinventory();
    }

    ~bookshop() {
        saveinventory();
    }

    void addbook() {
        string t, a, i, g;
        float c;
        int s;
        
        cout << "\nLet's add a book.\n";
        cin.ignore();
        cout << "Title: ";
        getline(cin, t);
        cout << "Author: ";
        getline(cin, a);
        cout << "ID: ";
        getline(cin, i);
        cout << "Genre: ";
        getline(cin, g);

        cout << "Cost: $";
        while (!(cin >> c)) {
            cout << "Invalid input. Please enter a number: $";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Stock: ";
        while (!(cin >> s)) {
            cout << "Invalid input. Please enter correctly: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        book b(t, a, i, g, c, s);
        inventory.push_back(b);
        cout << "Book added successfully.\n";
    }

    void listbooks() const {
        if (inventory.empty()) {
            cout << "\n(Empty store)\n";
            return;
        }

        cout << "\nList of books in the store:\n";
        for (size_t i = 0; i < inventory.size(); i++) {
            cout << "\n[Book #" << i + 1 << "]\n";
            inventory[i].display();
        }
    }

    void updatebook() {
        int id;
        listbooks();
        cout << "Enter the ID (number) of the book to update: ";
        cin >> id;
        cin.ignore();

        if (id < 1 || id > static_cast<int>(inventory.size())) {
            cout << "Invalid ID.\n";
            return;
        }

        book& b = inventory[id - 1];
        string tmp;
        float newcost;
        int newstock;

        cout << "Edit title (" << b.title << "): ";
        getline(cin, tmp);
        if (!tmp.empty()) b.title = tmp;

        cout << "Edit author (" << b.author << "): ";
        getline(cin, tmp);
        if (!tmp.empty()) b.author = tmp;

        cout << "Edit genre (" << b.genre << "): ";
        getline(cin, tmp);
        if (!tmp.empty()) b.genre = tmp;

        cout << "New cost? (0 = no change): $";
        while (!(cin >> newcost)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (newcost != 0) b.cost = newcost;

        cout << "New stock? (-1 = no change): ";
        while (!(cin >> newstock)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (newstock != -1) b.stock = newstock;

        cin.ignore();
        cout << "Book has been updated.\n";
    }

    void removebook() {
        int id;
        listbooks();
        cout << "Enter the ID (number) of the book to remove: ";
        cin >> id;
        cin.ignore();

        if (id < 1 || id > static_cast<int>(inventory.size())) {
            cout << "Invalid ID.\n";
            return;
        }

        inventory.erase(inventory.begin() + id - 1);
        cout << "Book has been erased.\n";
    }

    void buybook() {
        int id = 0, quantity = 0;
        listbooks();
        cout << "Want to purchase? (Enter ID): ";
        cin >> id;

        if (id < 1 || id > static_cast<int>(inventory.size())) {
            cout << "Invalid ID.\n";
            return;
        }

        book& chosen = inventory[id - 1];
        cout << "How many copies? ";
        cin >> quantity;

        if (quantity <= 0 || quantity > chosen.stock) {
            cout << "There are only " << chosen.stock << " copies available.\n";
            return;
        }

        float total = chosen.cost * quantity;
        chosen.stock -= quantity;
        cout << "Hurray! You bought it.\nTotal cost: $" << total << endl;
    }

    void searchbooks() const {
        if (inventory.empty()) {
            cout << "\n(No books in inventory)\n";
            return;
        }

        string keyword;
        cout << "\nEnter a search keyword (title, author, genre, or ID): ";
        cin.ignore();
        getline(cin, keyword);

        bool found = false;
        for (const auto& b : inventory) {
            if (b.title.find(keyword) != string::npos ||
                b.author.find(keyword) != string::npos ||
                b.genre.find(keyword) != string::npos ||
                b.id.find(keyword) != string::npos) {
                b.display();
                found = true;
            }
        }

        if (!found) {
            cout << "No books matching \"" << keyword << "\" found.\n";
        }
    }

    void menu() {
        int choice = -1;
        do {
            cout << "\n=== Welcome to the Book Store ===\n";
            cout << "1. Add book\n";
            cout << "2. List books\n";
            cout << "3. Update book\n";
            cout << "4. Remove book\n";
            cout << "5. Buy book\n";
            cout << "6. Search books\n";
            cout << "7. Exit\n";
            cout << "Pick anything of your choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: addbook(); break;
                case 2: listbooks(); break;
                case 3: updatebook(); break;
                case 4: removebook(); break;
                case 5: buybook(); break;
                case 6: searchbooks(); break;
                case 7: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice, try again :)\n";
            }
        } while (choice != 7);
    }
};

int main() {
    bookshop bs;
    bs.menu();
    return 0;
}
