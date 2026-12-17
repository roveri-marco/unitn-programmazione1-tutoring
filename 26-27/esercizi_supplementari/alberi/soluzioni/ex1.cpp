#include <climits>
#include <iostream>
using namespace std;

struct Tree {
    int value{};

    Tree* left{};
    Tree* right{};
};

bool addLeaf(Tree*&, int);
int height(const Tree*);
int countNodes(const Tree*);
void printIn(const Tree*);
void printPre(const Tree*);
void printPost(const Tree*);
bool isPerfect(const Tree*);
bool isComplete(const Tree*);
bool isBinarySearchUtil(const Tree*, int, int);
bool isBinarySearch(const Tree*);
Tree* arrayToTreeUtil(const int*, const int, const int);
Tree* arrayToTree(const int*, const int);
void treeToArrayUtil(const Tree*, int*, const int, const int);
int max(int, int, int);
int arraySize(const Tree*, int);
int* treeToArray(const Tree*, int&);
void deleteTree(Tree*&);

int main() {
    Tree* root1{};

    addLeaf(root1, 1);
    addLeaf(root1->left, 2);
    addLeaf(root1->right, 3);
    addLeaf(root1->left->left, 4);
    addLeaf(root1->right->left, 6);
    addLeaf(root1->right->right, 7);

    int dim1{};
    int* arr1 = treeToArray(root1, dim1);

    cout << "=== Tree 1 ===\n";
    cout << "In-order: ";
    printIn(root1);
    cout << "\nPost-order: ";
    printPost(root1);
    cout << "\nPre-order: ";
    printPre(root1);
    cout << "\nHeight: " << height(root1);
    cout << "\nNumber of nodes: " << dim1;
    cout << "\nIs perfect? " << boolalpha << isPerfect(root1);
    cout << "\nIs complete? " << boolalpha << isComplete(root1);
    cout << "\nIs binary search? " << boolalpha << isBinarySearch(root1);
    cout << "\nArray: ";
    for(int i = 0; i < dim1; i++)
        cout << arr1[i] << ' ';
    


    int dim2 = 6;
    int arr2[dim2] {8, 3, 10, 1, 6, 9};
    Tree* root2 = arrayToTree(arr2, dim2);

    cout << "\n\n===Tree 2===\n";
    cout << "Array: ";
    for(int i = 0; i < dim2; i++)
        cout << arr2[i] << ' ';
    cout << "\nIn-order: ";
    printIn(root2);
    cout << "\nIs binary search? " << boolalpha << isBinarySearch(root2) << endl;



    delete[] arr1;
    deleteTree(root1);
    deleteTree(root2);



    return 0;
}

bool addLeaf(Tree*& t, int v) {
    if(t == nullptr) {
        t = new (nothrow) Tree{v};

        if(t == nullptr) {
            cerr << "Error. No space available.\n";
            return false;
        }
        else {
            return true;
        }
    }
    else {
        t->value = v;
        return true;
    }
}

int height(const Tree* t) {
    if(t == nullptr)
        return -1;
    
    else return 1 + max(height(t->left), height(t->right));
}

int countNodes(const Tree* t) {
    if(t == nullptr)
        return 0;
    
    return 1 + countNodes(t->left) + countNodes(t->right);
}

void printIn(const Tree* t) {
    if(t== nullptr)
        return;

    printIn(t->left);
    cout << t->value << ' ';
    printIn(t->right);
}

void printPre(const Tree* t) {
    if(t == nullptr)
        return;
    
    cout << t->value << ' ';
    printPre(t->left);
    printPre(t->right);
}

void printPost(const Tree* t) {
    if(t == nullptr)
        return;
    
    printPost(t->left);
    printPost(t->right);
    cout << t->value << ' ';
}

bool isPerfect(const Tree* t) {
    if(t == nullptr)
        return true;

    int leftHeigth = height(t->left);
    int rightHigth = height(t->right);

    if(abs(leftHeigth - rightHigth) > 1)
        return false;
    
    return isPerfect(t->left) && isPerfect(t->right);
}

bool isComplete(const Tree* t) {
    if(t == nullptr)
        return true;
    
    int leftHeigth = height(t->left);
    int rightHeigth = height(t->right);

    if(leftHeigth != rightHeigth)
        return false;
    
    return isComplete(t->left) && isComplete(t->right);
}

bool isBinarySearchUtil(const Tree* t, int min, int max) {
    if(t == nullptr)
        return true;
    
    if(t->value < min || t->value > max)
        return false;
    
    return isBinarySearchUtil(t->left, min, t->value - 1) &&
            isBinarySearchUtil(t->right, t->value + 1, max);
}

bool isBinarySearch(const Tree* t) {
    return isBinarySearchUtil(t, INT_MIN, INT_MAX);
}

Tree* arrayToTreeUtil(const int* arr, const int index, const int dim) {
    if(index >= dim)
        return nullptr;

    Tree* root = new (nothrow) Tree{arr[index]};

    if(root == nullptr) {
        cerr << "Error. No space available";
        return nullptr;
    }

    root->left = arrayToTreeUtil(arr, index * 2 + 1, dim);
    root->right = arrayToTreeUtil(arr, index * 2 + 2, dim);

    return root;
}

Tree* arrayToTree(const int* arr, const int dim) {
    return arrayToTreeUtil(arr, 0, dim);
}

void treeToArrayUtil(const Tree* t, int* arr, const int index, const int dim) {
    if(t == nullptr || index >= dim) {
        return;
    }

    arr[index] = t->value;
    treeToArrayUtil(t->left, arr, index * 2 + 1, dim);
    treeToArrayUtil(t->right, arr, index * 2 + 2, dim);
}

int max(int a, int b, int c) {
    if(a > b) {
        if(a > c)
            return a;
        else
            return c;
    }
    else {
        if(b > c)
            return b;
        else
            return c;
    }
}

int arraySize(const Tree* t, int index = 0) {
    if(t == nullptr)
        return 0;

    return max(index + 1, arraySize(t->left, 2 * index + 1), arraySize(t->right, 2 * index + 2));
}

int* treeToArray(const Tree* t, int &dim) {
    dim = arraySize(t);

    int* arr = new int[dim];

    for(int i = 0; i < dim; i++)
        arr[i] = -1;

    treeToArrayUtil(t, arr, 0, dim);

    return arr;
}

void deleteTree(Tree*& t) {
    if(t == nullptr)
        return;

    deleteTree(t->left);
    deleteTree(t->right);

    delete t;
    t = nullptr;
}
