#include <iostream>
#include <string>

using namespace std;

// Node for Binary Search Tree (BST)
struct Book {
    int bookId;      // Unique key for BST insertion/searching
    string title;
    string author;
    string isbn;
    Book* left;
    Book* right;

    Book(int id, string t, string a, string i)
        : bookId(id), title(t), author(a), isbn(i), left(nullptr), right(nullptr) {}
};

class LibraryCatalog {
private:
    Book* root;

    // Recursive helper to insert a book
    Book* insertRec(Book* node, int id, string title, string author, string isbn) {
        if (node == nullptr) {
            cout << "Book added successfully.\n";
            return new Book(id, title, author, isbn);
        }

        if (id < node->bookId) {
            node->left = insertRec(node->left, id, title, author, isbn);
        } else if (id > node->bookId) {
            node->right = insertRec(node->right, id, title, author, isbn);
        } else {
            cout << "Error: Book with ID " << id << " already exists.\n";
        }
        return node;
    }

    // Recursive helper to search for a book by ID
    Book* searchRec(Book* node, int id) {
        if (node == nullptr || node->bookId == id) {
            return node;
        }
        if (id < node->bookId) {
            return searchRec(node->left, id);
        }
        return searchRec(node->right, id);
    }

    // Helper to find the node with the smallest Book ID (used in deletion)
    Book* findMin(Book* node) {
        while (node && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Recursive helper to delete a book by ID
    Book* deleteRec(Book* node, int id, bool& deleted) {
        if (node == nullptr) return nullptr;

        if (id < node->bookId) {
            node->left = deleteRec(node->left, id, deleted);
        } else if (id > node->bookId) {
            node->right = deleteRec(node->right, id, deleted);
        } else {
            deleted = true;

            // Case 1: No child or one child
            if (node->left == nullptr) {
                Book* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Book* temp = node->left;
                delete node;
                return temp;
            }

            // Case 2: Two children -> replace with inorder successor
            Book* temp = findMin(node->right);
            node->bookId = temp->bookId;
            node->title = temp->title;
            node->author = temp->author;
            node->isbn = temp->isbn;

            bool dummy = false;
            node->right = deleteRec(node->right, temp->bookId, dummy);
        }
        return node;
    }

    // In-order traversal to display books in sorted order (by Book ID)
    void inorderRec(Book* node) {
        if (node == nullptr) return;
        inorderRec(node->left);
        cout << "ID: " << node->bookId
             << " | Title: " << node->title
             << " | Author: " << node->author
             << " | ISBN: " << node->isbn << "\n";
        inorderRec(node->right);
    }

    // Recursive helper to count total books
    int countRec(Book* node) {
        if (node == nullptr) return 0;
        return 1 + countRec(node->left) + countRec(node->right);
    }

    // Recursive helper to free memory
    void destroyTree(Book* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    LibraryCatalog() : root(nullptr) {}

    ~LibraryCatalog() {
        destroyTree(root);
    }

    void addBook(int id, string title, string author, string isbn) {
        root = insertRec(root, id, title, author, isbn);
    }

    void deleteBook(int id) {
        bool deleted = false;
        root = deleteRec(root, id, deleted);
        if (deleted)
            cout << "Book with ID " << id << " deleted successfully.\n";
        else
            cout << "Book with ID " << id << " not found.\n";
    }

    void searchBook(int id) {
        Book* b = searchRec(root, id);
        if (b != nullptr) {
            cout << "\n--- Book Found ---\n";
            cout << "ID: " << b->bookId
                 << " | Title: " << b->title
                 << " | Author: " << b->author
                 << " | ISBN: " << b->isbn << "\n";
        } else {
            cout << "Book with ID " << id << " not found.\n";
        }
    }

    void displaySortedBooks() {
        if (root == nullptr) {
            cout << "\nCatalog is empty.\n";
            return;
        }
        cout << "\n--- Library Catalog (Sorted by Book ID) ---\n";
        inorderRec(root);
    }

    void countTotalBooks() {
        cout << "\nTotal books in the catalog: " << countRec(root) << "\n";
    }
};

int main() {
    LibraryCatalog catalog;

    // Sample initial books
    catalog.addBook(105, "Data Structures in C++", "Mark Allen Weiss", "978-0132847377");
    catalog.addBook(102, "Clean Code", "Robert C. Martin", "978-0132350884");
    catalog.addBook(108, "Introduction to Algorithms", "CLRS", "978-0262033848");
    catalog.addBook(101, "The C++ Programming Language", "Bjarne Stroustrup", "978-0321563842");

    int choice, id;
    string title, author, isbn;

    while (true) {
        cout << "\n=== Library Catalog System (BST) ===\n";
        cout << "1. Add New Book\n";
        cout << "2. Delete Book (by ID)\n";
        cout << "3. Search Book (by ID)\n";
        cout << "4. Display All Books (Sorted)\n";
        cout << "5. Count Total Books\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline from buffer

        switch (choice) {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                cout << "Enter ISBN: ";
                getline(cin, isbn);
                catalog.addBook(id, title, author, isbn);
                break;

            case 2:
                cout << "Enter Book ID to delete: ";
                cin >> id;
                catalog.deleteBook(id);
                break;

            case 3:
                cout << "Enter Book ID to search: ";
                cin >> id;
                catalog.searchBook(id);
                break;

            case 4:
                catalog.displaySortedBooks();
                break;

            case 5:
                catalog.countTotalBooks();
                break;

            case 6:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}