#include <iostream>
#include <vector>
#include <sstream>


using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k = 0) : key(k), left(nullptr), right(nullptr) {}
};

bool DefaultLess(int a, int b) {
    return a < b;
}

class BinaryTree {
public:
    using Compare = bool(*)(int, int);

    BinaryTree(Compare _cmp) : root(nullptr), cmp(_cmp) {}

    void Reserve(size_t n) {
        nodes.reserve(n);
    }

    void Add(int x) {
        Node* newNode = createNode(x);

        if (root == nullptr) {
            root = newNode;
            return;
        }

        Node* cur = root;
        while (true) {
            if (cmp(x, cur->key)) {
                if (cur->left == nullptr) {
                    cur->left = newNode;
                    return;
                }
                cur = cur->left;
            } else {
                if (cur->right == nullptr) {
                    cur->right = newNode;
                    return;
                }
                cur = cur->right;
            }
        }
    }

    void PrintInOrder() const {
        vector<Node*> st;
        st.reserve(nodes.size());

        Node* cur = root;
        bool first = true;

        while (cur != nullptr || !st.empty()) {
            while (cur != nullptr) {
                st.push_back(cur);
                cur = cur->left;
            }

            cur = st.back();
            st.pop_back();

            if (!first) cout << ' ';
            first = false;
            cout << cur->key;

            cur = cur->right;
        }
        cout << "\n";
    }

private:
    Node* root;
    Compare cmp;

    vector<Node> nodes;

    Node* createNode(int x) {
        nodes.emplace_back(x);
        return &nodes.back();
    }
};

int main() {
        vector<string> tests = {
            "3\n"
            "2 1 3\n",

            "5\n"
            "1 2 3 4 5\n",

            "6\n"
            "2 2 2 1 3 2\n",

            "7\n"
            "0 -1 5 -3 2 -1 4\n"
        };

        for (int t = 0; t < (int)tests.size(); ++t) {
            cout << "TEST " << (t + 1) << "\n";
            cout << "INPUT:\n" << tests[t] << "OUTPUT:\n";

            istringstream in(tests[t]);

            int n;
            in >> n;

            BinaryTree tree(DefaultLess);
            tree.Reserve((size_t)n);

            for (int i = 0; i < n; ++i) {
                int x;
                in >> x;
                tree.Add(x);
            }

            tree.PrintInOrder();
            cout << "\n";
        }

        return 0;
    }