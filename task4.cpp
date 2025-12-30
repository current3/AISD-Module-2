#include <iostream>
#include <algorithm>
#include <cassert>
#include <vector>
#include <sstream>

template <typename T>
class AvlTree
{
    struct Node
    {
        Node(const T &data)
        : data(data), left(nullptr), right(nullptr), height(1), size(1)
        {
        }

        T data;
        Node *left;
        Node *right;
        size_t height;
        size_t size;
    };

public:
    AvlTree()
    : root(nullptr)
    {
    }

    ~AvlTree()
    {
        destroyTree(root);
    }

    void Add(const T &data)
    {
        root = addInternal(root, data);
    }

    void Delete(const T &data)
    {
        root = deleteInternal(root, data);
    }

    T GetKth(int k) const
    {
        assert(root != nullptr);
        assert(k >= 0 && (size_t)k < getSize(root));

        Node *tmp = root;
        while (tmp)
        {
            size_t leftSize = getSize(tmp->left);

            if ((size_t)k < leftSize)
            {
                tmp = tmp->left;
            }
            else if ((size_t)k == leftSize)
            {
                return tmp->data;
            }
            else
            {
                k -= (int)leftSize + 1;
                tmp = tmp->right;
            }
        }

        return T();
    }

private:
    void destroyTree(Node *node)
    {
        if (node)
        {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

    Node* deleteInternal(Node *node, const T &data)
    {
        if (!node)
            return nullptr;

        if (node->data < data)
            node->right = deleteInternal(node->right, data);
        else if (node->data > data)
            node->left = deleteInternal(node->left, data);
        else
        {
            Node *left = node->left;
            Node *right = node->right;

            delete node;

            if (!right)
                return left;

            Node *min = findMin(right);
            min->right = removeMin(right);
            min->left = left;

            return doBalance(min);
        }

        return doBalance(node);
    }

    Node* findMin(Node *node)
    {
        while (node->left)
            node = node->left;
        return node;
    }

    Node* removeMin(Node *node)
    {
        if (!node->left)
            return node->right;
        node->left = removeMin(node->left);
        return doBalance(node);
    }

    Node* addInternal(Node *node, const T &data)
    {
        if (!node)
            return new Node(data);

        if (node->data <= data)
            node->right = addInternal(node->right, data);
        else
            node->left = addInternal(node->left, data);

        return doBalance(node);
    }

    size_t getHeight(Node *node)
    {
        return node ? node->height : 0;
    }

    size_t getSize(Node *node) const
    {
        return node ? node->size : 0;
    }

    void fixHeight(Node *node)
    {
        node->height = std::max(getHeight(node->left), getHeight(node->right)) + 1;
    }

    void fixSize(Node *node)
    {
        node->size = getSize(node->left) + getSize(node->right) + 1;
    }

    int getBalance(Node *node)
    {
        return (int)getHeight(node->right) - (int)getHeight(node->left);
    }

    Node* rotateLeft(Node *node)
    {
        Node *tmp = node->right;
        node->right = tmp->left;
        tmp->left = node;

        fixHeight(node);
        fixSize(node);
        fixHeight(tmp);
        fixSize(tmp);

        return tmp;
    }

    Node* rotateRight(Node *node)
    {
        Node *tmp = node->left;
        node->left = tmp->right;
        tmp->right = node;

        fixHeight(node);
        fixSize(node);
        fixHeight(tmp);
        fixSize(tmp);

        return tmp;
    }

    Node* doBalance(Node *node)
    {
        fixHeight(node);
        fixSize(node);

        switch (getBalance(node))
        {
            case 2:
            {
                if (getBalance(node->right) < 0)
                    node->right = rotateRight(node->right);
                return rotateLeft(node);
            }
            case -2:
            {
                if (getBalance(node->left) > 0)
                    node->left = rotateLeft(node->left);
                return rotateRight(node);
            }
            default:
                return node;
        }
    }

    Node *root;
};

int main(){
    std::vector<std::string> tests = {
            "5\n"
            "40 0\n"
            "10 1\n"
            "4 1\n"
            "-10 0\n"
            "50 2\n",

            "6\n"
            "5 0\n"
            "3 0\n"
            "7 2\n"
            "-3 0\n"
            "6 1\n"
            "-10 0\n",

            "9\n"
            "30 0\n"
            "20 0\n"
            "10 0\n"
            "25 2\n"
            "40 4\n"
            "-20 1\n"
            "35 3\n"
            "50 4\n"
            "-10 0\n"
        };

        for (int t = 0; t < (int)tests.size(); ++t)
        {
            std::cout << "TEST " << (t + 1) << "\n";
            std::cout << "INPUT:\n" << tests[t] << "OUTPUT:\n";

            std::istringstream in(tests[t]);

            int N;
            in >> N;

            AvlTree<int> tree;

            for (int i = 0; i < N; ++i)
            {
                int A, k;
                in >> A >> k;

                if (A > 0)
                    tree.Add(A);
                else
                    tree.Delete(-A);

                std::cout << tree.GetKth(k) << "\n";
            }

            std::cout << "\n";
        }

        return 0;
    }

