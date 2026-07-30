#ifndef GAMELIST_H
#define GAMELIST_H

#include <iostream>

using namespace std;

template <typename T>
class GameList {
private:
    T** items;
    int capacity;
    int count;
    void resize() {
        capacity *= 2;
        T** newItems = new T * [capacity];
        for (int i = 0; i < count; i++) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
    }
public:
    GameList(int initialCapacity = 10) {
        capacity = initialCapacity;
        count = 0;
        items = new T * [capacity];
    }
    ~GameList() {
        clear();
        delete[] items;
    }
    void add(T* item) {
        if (count >= capacity) {
            resize();
        }
        items[count++] = item;
    }
    T* get(int index) const {
        if (index >= 0 && index < count) {
            return items[index];
        }
        return nullptr;
    }
    void removeAt(int index) {
        if (index >= 0 && index < count) {
            delete items[index];
            for (int i = index; i < count - 1; i++) {
                items[i] = items[i + 1];
            }
            count--;
        }
    }
    void removeInactive() {
        for (int i = count - 1; i >= 0; i--) {
            if (items[i] && !items[i]->isActive()) {
                removeAt(i);
            }
        }
    }
    int size() const { return count; }
    void clear() {
        for (int i = 0; i < count; i++) {
            delete items[i];
        }
        count = 0;
    }
    T* operator[](int index) const {
        return get(index);
    }
};
template <typename T>
T findMax(T a, T b) {
    return (a > b) ? a : b;
}
#endif // GAMELIST_H


