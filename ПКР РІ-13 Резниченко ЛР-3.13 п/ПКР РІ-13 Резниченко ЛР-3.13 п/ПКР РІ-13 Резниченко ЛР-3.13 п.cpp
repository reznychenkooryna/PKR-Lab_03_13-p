#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <limits>

using namespace std;

// Структура даних про товар
struct Price {
    string shopName;
    double cost;
    bool isEndOfWord;

    Price() : shopName(""), cost(0.0), isEndOfWord(false) {}
};

// Вузол префіксного дерева
struct TreeNode {
    map<char, TreeNode*> children;
    Price* data;

    TreeNode() : data(nullptr) {}
};

// --- Підпрограми опрацювання дерева ---

TreeNode* createTreeNode() {
    return new TreeNode();
}

void insertProduct(TreeNode* root, string product, string shop, double cost) {
    TreeNode* current = root;
    for (size_t i = 0; i < product.length(); ++i) {
        char ch = product[i];
        if (current->children.find(ch) == current->children.end()) {
            current->children[ch] = createTreeNode();
        }
        current = current->children[ch];
    }
    if (current->data == nullptr) {
        current->data = new Price();
    }
    current->data->shopName = shop;
    current->data->cost = cost;
    current->data->isEndOfWord = true;
}

Price* searchProduct(TreeNode* root, string product) {
    TreeNode* current = root;
    for (size_t i = 0; i < product.length(); ++i) {
        char ch = product[i];
        if (current->children.find(ch) == current->children.end()) {
            return nullptr;
        }
        current = current->children[ch];
    }
    if (current != nullptr && current->data != nullptr && current->data->isEndOfWord) {
        return current->data;
    }
    return nullptr;
}

// Перегляд усіх товарів (класичні ітератори замість [ch, child])
void displayTree(TreeNode* root, string currentPrefix) {
    if (root == nullptr) return;

    if (root->data != nullptr && root->data->isEndOfWord) {
        cout << left << setw(15) << currentPrefix << " | "
            << setw(15) << root->data->shopName << " | "
            << fixed << setprecision(2) << root->data->cost << " UAH" << endl;
    }

    for (map<char, TreeNode*>::iterator it = root->children.begin(); it != root->children.end(); ++it) {
        displayTree(it->second, currentPrefix + it->first);
    }
}

// Очищення пам'яті (класичні ітератори)
void clearTree(TreeNode* root) {
    if (root == nullptr) return;

    for (map<char, TreeNode*>::iterator it = root->children.begin(); it != root->children.end(); ++it) {
        clearTree(it->second);
    }

    if (root->data) delete root->data;
    delete root;
}

// --- Робота з файлами ---

void saveToFileRecursive(TreeNode* root, string currentPrefix, ofstream& outFile) {
    if (root->data && root->data->isEndOfWord) {
        outFile << currentPrefix << "\n" << root->data->shopName << "\n" << root->data->cost << "\n";
    }
    for (map<char, TreeNode*>::iterator it = root->children.begin(); it != root->children.end(); ++it) {
        saveToFileRecursive(it->second, currentPrefix + it->first, outFile);
    }
}

void loadFromFile(TreeNode* root, string filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "File not found!" << endl;
        return;
    }
    string p, s;
    double c;
    while (getline(inFile, p) && getline(inFile, s) && (inFile >> c)) {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        insertProduct(root, p, s, c);
    }
    inFile.close();
    cout << "Data loaded successfully." << endl;
}

// --- Меню ---

int main() {
    TreeNode* root = createTreeNode();
    int choice;
    string fname, prod, shop;
    double cost;

    do {
        cout << "\n========== TREE MENU ==========" << endl;
        cout << "1. Add product\n2. View all products\n3. Find product info\n4. Save to file\n5. Load from file\n0. Exit" << endl;
        cout << "Select option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter product name: "; cin >> prod;
            cout << "Enter shop name: "; cin >> shop;
            cout << "Enter cost: "; cin >> cost;
            insertProduct(root, prod, shop, cost);
            break;
        case 2:
            cout << "\n" << left << setw(15) << "Product" << " | " << setw(15) << "Shop" << " | " << "Price" << endl;
            cout << "-----------------------------------------------" << endl;
            displayTree(root, "");
            break;
        case 3:
            cout << "Search for: "; cin >> prod;
            {
                Price* res = searchProduct(root, prod);
                if (res) cout << "Available at " << res->shopName << " for " << res->cost << " UAH" << endl;
                else cout << "Product not found!" << endl;
            }
            break;
        case 4:
            cout << "Enter filename: "; cin >> fname;
            {
                ofstream out(fname);
                if (out) {
                    saveToFileRecursive(root, "", out);
                    cout << "Saved." << endl;
                }
            }
            break;
        case 5:
            cout << "Enter filename: "; cin >> fname;
            loadFromFile(root, fname);
            break;
        }
    } while (choice != 0);

    clearTree(root);
    return 0;
}