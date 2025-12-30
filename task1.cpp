#include<vector>
#include<iostream>
#include<cassert>
#include<string>
#include <sstream>

const size_t InitSize = 8;

template<typename T, typename H>
class HashTable {
public:
	HashTable(H _hasher);
	~HashTable();

	bool AddKey(const T& key);

	bool DeleteKey(const T& key);

	bool HasKey(const T& key) const;

private:

	enum CellState { Empty, Deleted, WithKey };

	struct HashTableCell {
		T Key;
		size_t Hash1 = 0;
		size_t Hash2 = 0;
		CellState State = Empty;
	};

	H hasher1;
	H hasher2;
	std::vector<HashTableCell> table;
	size_t keysCount;

	void growTable();
};

template<typename T, typename H>
HashTable<T, H>::HashTable(H _hasher) :
	hasher1(_hasher),
	hasher2(H(277)),
	table(InitSize),
	keysCount(0)
{
}

template<typename T, typename H>
HashTable<T, H>::~HashTable()
{
}

template<typename T, typename H>
bool HashTable<T, H>::HasKey(const T& key) const
{
	size_t hash1 = hasher1(key);
	size_t hash2 = hasher2(key);

	size_t step = (hash2 | 1) & (table.size() - 1);
	if (step == 0) step = 1;

	for (int i = 0; i < table.size(); ++i) {
		size_t index = (hash1 + i * step) & (table.size() - 1);
		const HashTableCell& cell = table[index];

		if (cell.State == Empty) {
			return false;
		}
		if (cell.State == WithKey && cell.Key == key) {
			return true;
		}
	}
	return false;
}

template<typename T, typename H>
bool HashTable<T, H>::AddKey(const T& key)
{
	if ((keysCount + 1) * 4 >= table.size() * 3) {
		growTable();
	}

	size_t hash1 = hasher1(key);
	size_t hash2 = hasher2(key);

	size_t step = (hash2 | 1) & (table.size() - 1);
	if (step == 0) step = 1;

	size_t firstDeletedIndex = (size_t)-1;

	for (int i = 0; i < table.size(); ++i) {
		size_t index = (hash1 + i * step) & (table.size() - 1);

		if (table[index].State == WithKey) {
			if (table[index].Key == key) {
				return false;
			}
			continue;
		}

		if (table[index].State == Deleted) {
			if (firstDeletedIndex == (size_t)-1) {
				firstDeletedIndex = index;
			}
			continue;
		}

		// Empty
		if (firstDeletedIndex != (size_t)-1) {
			index = firstDeletedIndex;
		}

		table[index].Key = key;
		table[index].Hash1 = hash1;
		table[index].Hash2 = hash2;
		table[index].State = WithKey;

		++keysCount;
		return true;
	}

	growTable();
	return AddKey(key);
}

template<typename T, typename H>
bool HashTable<T, H>::DeleteKey(const T& key)
{
	size_t hash1 = hasher1(key);
	size_t hash2 = hasher2(key);

	size_t step = (hash2 | 1) & (table.size() - 1);
	if (step == 0) step = 1;

	for (int i = 0; i < table.size(); ++i) {
		size_t index = (hash1 + i * step) & (table.size() - 1);

		if (table[index].State == Empty) {
			return false;
		}

		if (table[index].State == WithKey && table[index].Key == key) {
			table[index].Key.clear();
			table[index].State = Deleted;
			--keysCount;
			return true;
		}
	}
	return false;
}

template<typename T, typename H>
void HashTable<T, H>::growTable()
{
	std::vector<HashTableCell> newTable(table.size() * 2);

	for (int i = 0; i < table.size(); ++i) {
		if (table[i].State != WithKey) {
			continue;
		}

		size_t hash1 = table[i].Hash1;
		size_t hash2 = table[i].Hash2;

		size_t step = (hash2 | 1) & (newTable.size() - 1);
		if (step == 0) step = 1;

		for (int j = 0; j < newTable.size(); ++j) {
			size_t index = (hash1 + j * step) & (newTable.size() - 1);
			if (newTable[index].State == Empty) {
				newTable[index].Key = table[i].Key;
				newTable[index].Hash1 = hash1;
				newTable[index].Hash2 = hash2;
				newTable[index].State = WithKey;
				break;
			}
		}
	}

	table = std::move(newTable);
}

struct StringHasher {
	StringHasher(size_t _p) : p(_p) {}
	size_t operator()(const std::string& key) const {
		size_t hash = 0;
		for (const char& c : key) {
			hash = hash * p + c;
		}
		return hash;
	}
private:
	size_t p;
};

int main()
{
        std::vector<std::string> tests = {
            "+ hello\n"
            "+ bye\n"
            "? bye\n"
            "? b\n"
            "- bye\n"
            "? bye\n"
            "? hello\n",

            "+ aa\n"
            "+ aa\n"
            "? aa\n"
            "- bb\n"
            "? bb\n"
            "- aa\n"
            "- aa\n"
            "? aa\n",

            "+ k1\n"
            "+ k2\n"
            "+ k3\n"
            "+ k4\n"
            "+ k5\n"
            "+ k6\n"
            "? k1\n"
            "? k6\n"
            "- k3\n"
            "? k3\n"
            "+ k3\n"
            "? k3\n"
            "? z\n"
        };

        for (int t = 0; t < (int)tests.size(); ++t) {
            std::cout << "TEST " << (t + 1) << "\n";
            std::cout << "INPUT:\n" << tests[t] << "OUTPUT:\n";

            std::istringstream in(tests[t]);

            StringHasher hasher(137);
            HashTable<std::string, StringHasher> table(hasher);

            char op = 0;
            std::string word;
            while (in >> op >> word) {
                switch (op) {
                case '+':
                    std::cout << (table.AddKey(word) ? "OK" : "FAIL") << std::endl;
                    break;
                case '-':
                    std::cout << (table.DeleteKey(word) ? "OK" : "FAIL") << std::endl;
                    break;
                case '?':
                    std::cout << (table.HasKey(word) ? "OK" : "FAIL") << std::endl;
                    break;
                }
            }

            std::cout << "\n";
        }
        return 0;
    }