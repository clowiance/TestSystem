#include <vector>

template<typename T>
class pair {
private:
    struct pair_item {
        std::string key;
        T value;
    };
    std::vector<pair_item> pairs;

public:
    void insert(const std::string& key, const T& value) {
        for (auto& pair : pairs) {
            if (pair.key == key) {
                pair.value = value;
                return;
            }
        }
        pairs.push_back({ key, value });
    }

    T* find(const std::string& key) {
        for (auto& pair : pairs) {
            if (pair.key == key) {
                return &pair.value;
            }
        }
        return nullptr;
    }

    const T* find(const std::string& key) const {
        for (const auto& pair : pairs) {
            if (pair.key == key) {
                return &pair.value;
            }
        }
        return nullptr;
    }

    bool erase(const std::string& key) {
        for (size_t i = 0; i < pairs.size(); ++i) {
            if (pairs[i].key == key) {
                pairs.erase(pairs.begin() + i);
                return true;
            }
        }
        return false;
    }

    const std::vector<pair_item>& get_all() const {
        return pairs;
    }
};
