#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <set>
#include <variant>

class pylist {
private:
    struct ListData;
    using Element = std::variant<int, std::shared_ptr<ListData>>;

    struct ListData {
        std::vector<Element> elements;
    };

    std::shared_ptr<ListData> data;
    Element* element_ptr;  // For proxy behavior
    int proxy_id;  // To track which proxy this is

    static int next_proxy_id;

    void print_helper(std::ostream& os, std::set<void*>& visited) const {
        if (element_ptr) {
            if (std::holds_alternative<int>(*element_ptr)) {
                os << std::get<int>(*element_ptr);
            } else {
                auto list_ptr = std::get<std::shared_ptr<ListData>>(*element_ptr);
                void* ptr = (void*)list_ptr.get();
                if (visited.count(ptr)) {
                    os << "[...]";
                    return;
                }
                visited.insert(ptr);

                os << "[";
                for (size_t i = 0; i < list_ptr->elements.size(); i++) {
                    if (i > 0) os << ", ";
                    if (std::holds_alternative<int>(list_ptr->elements[i])) {
                        os << std::get<int>(list_ptr->elements[i]);
                    } else {
                        pylist temp;
                        temp.data = std::get<std::shared_ptr<ListData>>(list_ptr->elements[i]);
                        temp.element_ptr = nullptr;
                        temp.print_helper(os, visited);
                    }
                }
                os << "]";

                visited.erase(ptr);
            }
        } else {
            void* ptr = (void*)data.get();
            if (visited.count(ptr)) {
                os << "[...]";
                return;
            }
            visited.insert(ptr);

            os << "[";
            for (size_t i = 0; i < data->elements.size(); i++) {
                if (i > 0) os << ", ";
                if (std::holds_alternative<int>(data->elements[i])) {
                    os << std::get<int>(data->elements[i]);
                } else {
                    pylist temp;
                    temp.data = std::get<std::shared_ptr<ListData>>(data->elements[i]);
                    temp.element_ptr = nullptr;
                    temp.print_helper(os, visited);
                }
            }
            os << "]";

            visited.erase(ptr);
        }
    }

    std::shared_ptr<ListData> get_list_data() const {
        if (element_ptr) {
            if (std::holds_alternative<std::shared_ptr<ListData>>(*element_ptr)) {
                return std::get<std::shared_ptr<ListData>>(*element_ptr);
            } else {
                // element_ptr points to an int, but we need a list
                // This should not happen - create a temp list
                static auto empty_list = std::make_shared<ListData>();
                return empty_list;
            }
        }
        return data;
    }

public:
    pylist() : data(std::make_shared<ListData>()), element_ptr(nullptr), proxy_id(0) {}

    pylist(int val) : data(std::make_shared<ListData>()), element_ptr(nullptr), proxy_id(0) {
        data->elements.push_back(val);
    }

    void append(int val) {
        get_list_data()->elements.push_back(val);
    }

    void append(const pylist& x) {
        if (x.element_ptr) {
            get_list_data()->elements.push_back(*x.element_ptr);
        } else {
            get_list_data()->elements.push_back(x.data);
        }
    }

    pylist pop() {
        auto list_data = get_list_data();
        Element elem = list_data->elements.back();
        list_data->elements.pop_back();

        if (std::holds_alternative<int>(elem)) {
            return pylist(std::get<int>(elem));
        } else {
            pylist result;
            result.data = std::get<std::shared_ptr<ListData>>(elem);
            result.element_ptr = nullptr;
            return result;
        }
    }

    pylist& operator[](size_t i) {
        static thread_local pylist temp_wrappers[10];  // Support up to 10 nested [] calls
        static thread_local int wrapper_index = 0;

        int idx = wrapper_index;
        wrapper_index = (wrapper_index + 1) % 10;

        auto list_data = get_list_data();
        temp_wrappers[idx].data = nullptr;
        temp_wrappers[idx].element_ptr = &list_data->elements[i];
        temp_wrappers[idx].proxy_id = next_proxy_id++;
        return temp_wrappers[idx];
    }

    pylist& operator=(const pylist& other) {
        if (this == &other) return *this;  // Self-assignment

        if (element_ptr) {
            if (other.element_ptr) {
                // Both are proxies - copy the element value
                Element temp_elem = *other.element_ptr;  // Make a copy first
                *element_ptr = temp_elem;
            } else {
                // other is a regular list
                *element_ptr = other.data;
            }
        } else {
            if (other.element_ptr) {
                // This shouldn't happen in normal usage, but handle it
                if (std::holds_alternative<int>(*other.element_ptr)) {
                    data = std::make_shared<ListData>();
                    data->elements.push_back(*other.element_ptr);
                } else {
                    data = std::get<std::shared_ptr<ListData>>(*other.element_ptr);
                }
            } else {
                // Both are regular lists - share the data
                data = other.data;
            }
        }
        return *this;
    }

    pylist& operator=(int val) {
        if (element_ptr) {
            *element_ptr = val;
        } else {
            data = std::make_shared<ListData>();
            data->elements.push_back(val);
        }
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const pylist& ls) {
        std::set<void*> visited;
        ls.print_helper(os, visited);
        return os;
    }

    operator int() const {
        if (element_ptr) {
            if (std::holds_alternative<int>(*element_ptr)) {
                return std::get<int>(*element_ptr);
            } else {
                auto list_data = std::get<std::shared_ptr<ListData>>(*element_ptr);
                if (!list_data->elements.empty() && std::holds_alternative<int>(list_data->elements[0])) {
                    return std::get<int>(list_data->elements[0]);
                }
            }
        } else {
            if (!data->elements.empty() && std::holds_alternative<int>(data->elements[0])) {
                return std::get<int>(data->elements[0]);
            }
        }
        return 0;
    }
};

int pylist::next_proxy_id = 0;

#endif //PYLIST_H
