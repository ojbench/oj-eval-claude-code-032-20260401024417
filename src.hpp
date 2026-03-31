#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <memory>
#include <vector>

class pylist {
private:
    struct ListData {
        std::vector<pylist> elements;
    };

    std::shared_ptr<ListData> data;
    std::shared_ptr<int> int_ptr;

public:
    pylist() : data(std::make_shared<ListData>()), int_ptr(nullptr) {}

    pylist(int value) : data(nullptr), int_ptr(std::make_shared<int>(value)) {}

    bool is_int() const {
        return int_ptr != nullptr;
    }

    bool is_list() const {
        return data != nullptr;
    }

    void append(int x) {
        if (data) {
            data->elements.push_back(pylist(x));
        }
    }

    void append(const pylist &x) {
        if (data) {
            data->elements.push_back(x);
        }
    }

    pylist pop() {
        if (data && !data->elements.empty()) {
            pylist last = data->elements.back();
            data->elements.pop_back();
            return last;
        }
        return pylist();
    }

    pylist& operator[](size_t i) {
        if (data && i < data->elements.size()) {
            return data->elements[i];
        }
        static pylist dummy;
        return dummy;
    }

    pylist& operator=(const pylist& other) {
        if (this != &other) {
            data = other.data;
            int_ptr = other.int_ptr;
        }
        return *this;
    }

    pylist& operator=(int value) {
        data = nullptr;
        int_ptr = std::make_shared<int>(value);
        return *this;
    }

    friend std::ostream& operator<<(std::ostream &os, const pylist &ls) {
        if (ls.int_ptr) {
            os << *ls.int_ptr;
        } else if (ls.data) {
            os << "[";
            for (size_t i = 0; i < ls.data->elements.size(); ++i) {
                if (i > 0) os << ", ";
                os << ls.data->elements[i];
            }
            os << "]";
        }
        return os;
    }

    operator int() const {
        if (int_ptr) {
            return *int_ptr;
        }
        return 0;
    }
};

#endif //PYLIST_H
