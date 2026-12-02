#include <iostream>
#include <string>
using namespace std;
struct Node {
    string keyword;
    string meaning;
    Node* left;
    Node* right;

    Node(string k, string m) {
        keyword = k;
        meaning = m;
        left = right = nullptr;
    }
};

class DictionaryBST {
private:
    Node* root;

    Node* insert(Node* root, string key, string meaning) {
        if (!root) {
            return new Node(key, meaning);
        }
        if (key < root->keyword) {
            root->left = insert(root->left, key, meaning);
        } else if (key > root->keyword) {
            root->right = insert(root->right, key, meaning);
        } else {
            // Duplicate keyword, update meaning
            root->meaning = meaning;
        }
        return root;
    }

    Node* findMin(Node* root) {
        while (root && root->left != nullptr)
            root = root->left;
        return root;
    }

    Node* deleteNode(Node* root, string key) {
        if (!root) return nullptr;

        if (key < root->keyword) {
            root->left = deleteNode(root->left, key);
        } else if (key > root->keyword) {
            root->right = deleteNode(root->right, key);
        } else {
            // Node found
            if (!root->left) {
                Node* temp = root->right;
                delete root;
                return temp;
            } else if (!root->right) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            // Node with two children
            Node* temp = findMin(root->right);
            root->keyword = temp->keyword;
            root->meaning = temp->meaning;
            root->right = deleteNode(root->right, temp->keyword);
        }
        return root;
    }

    void inorder(Node* root) {
        if (root) {
            inorder(root->left);
            cout << root->keyword << " : " << root->meaning << endl;
            inorder(root->right);
        }
    }

    void reverseInorder(Node* root) {
        if (root) {
            reverseInorder(root->right);
            cout << root->keyword << " : " << root->meaning << endl;
            reverseInorder(root->left);
        }
    }

    Node* search(Node* root, string key) {
        if (!root || root->keyword == key)
            return root;
        if (key < root->keyword)
            return search(root->left, key);
        else
            return search(root->right, key);
    }

    int height(Node* root) {
        if (!root) return 0;
        int lh = height(root->left);
        int rh = height(root->right);
        return max(lh, rh) + 1;
    }

public:
    DictionaryBST() { root = nullptr; }

    void add(string key, string meaning) {
        root = insert(root, key, meaning);
    }

    void deleteKey(string key) {
        root = deleteNode(root, key);
    }

    void updateMeaning(string key, string newMeaning) {
        Node* node = search(root, key);
        if (node) {
            node->meaning = newMeaning;
            cout << "Meaning updated for keyword \"" << key << "\".\n";
        } else {
            cout << "Keyword not found.\n";
        }
    }

    void displayAscending() {
        cout << "Dictionary in Ascending order:\n";
        inorder(root);
    }

    void displayDescending() {
        cout << "Dictionary in Descending order:\n";
        reverseInorder(root);
    }

    void maxComparisons() {
        int h = height(root);
        cout << "Maximum comparisons required to find any keyword: " << h << endl;
    }
};

int main() {
    DictionaryBST dict;
    int choice;
    string key, meaning;

    do {
        cout << "\nDictionary Operations:\n";
        cout << "1. Add Keyword\n2. Delete Keyword\n3. Update Meaning\n4. Display Ascending\n5. Display Descending\n6. Max Comparisons\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();  // to ignore leftover newline

        switch (choice) {
            case 1:
                cout << "Enter keyword: ";
                getline(cin, key);
                cout << "Enter meaning: ";
                getline(cin, meaning);
                dict.add(key, meaning);
                cout << "Keyword added/updated.\n";
                break;
            case 2:
                cout << "Enter keyword to delete: ";
                getline(cin, key);
                dict.deleteKey(key);
                cout << "Keyword deleted if it existed.\n";
                break;
            case 3:
                cout << "Enter keyword to update: ";
                getline(cin, key);
                cout << "Enter new meaning: ";
                getline(cin, meaning);
                dict.updateMeaning(key, meaning);
                break;
            case 4:
                dict.displayAscending();
                break;
            case 5:
                dict.displayDescending();
                break;
            case 6:
                dict.maxComparisons();
              return 0;     
              break;
            case 7:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 7);
}