#include <gtest/gtest.h>
#include "stack.hpp"
#include "allocator.hpp"
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <string>

// Тест 1: Базовые операции стека
TEST(StackTest, BasicStackOperations) {
    FixedCustomMemoryResource pool(1024);
    Stack<int, std::pmr::polymorphic_allocator<int>> stack(0, &pool);
    
    EXPECT_EQ(stack.size(), 0);
    
    stack.push(1);
    EXPECT_EQ(stack.size(), 1);
    EXPECT_EQ(stack.front(), 1);
    
    stack.push(2);
    stack.push(3);
    EXPECT_EQ(stack.size(), 3);
    EXPECT_EQ(stack.front(), 3);
    
    stack.pop();
    EXPECT_EQ(stack.size(), 2);
    EXPECT_EQ(stack.front(), 2);
    
    stack.clear();
    EXPECT_EQ(stack.size(), 0);
}

// Тест 2: Конструкторы стека
TEST(StackTest, StackConstructors) {
    FixedCustomMemoryResource pool(2048);
    
    // Конструктор с размером
    Stack<int, std::pmr::polymorphic_allocator<int>> stack1(5, &pool);
    EXPECT_EQ(stack1.size(), 5);
    
    // Конструктор с размером и значением
    Stack<int, std::pmr::polymorphic_allocator<int>> stack2(3, 42, &pool);
    EXPECT_EQ(stack2.size(), 3);
    
    // Проверяем, что все элементы инициализированы значением 42
    for (auto it = stack2.begin(); it != stack2.end(); ++it) {
        EXPECT_EQ(*it, 42);
    }
    
    // Конструктор со списком инициализации
    Stack<int, std::pmr::polymorphic_allocator<int>> stack3({1, 2, 3}, &pool);
    EXPECT_EQ(stack3.size(), 3);
    EXPECT_EQ(stack3.front(), 3);
}

// Тест 3: Копирование и перемещение стека
TEST(StackTest, StackCopyAndMove) {
    FixedCustomMemoryResource pool(1024);
    
    Stack<int, std::pmr::polymorphic_allocator<int>> original({1, 2, 3}, &pool);
    
    // Копирование конструктором
    Stack<int, std::pmr::polymorphic_allocator<int>> copy(original);
    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(original.size(), 3);
    
    // Присваивание копированием
    Stack<int, std::pmr::polymorphic_allocator<int>> assigned(0, &pool);
    assigned = original;
    EXPECT_EQ(assigned.size(), 3);
    EXPECT_EQ(assigned.front(), 3);
    
    // Перемещение конструктором
    Stack<int, std::pmr::polymorphic_allocator<int>> moved(std::move(original));
    EXPECT_EQ(moved.size(), 3);
    EXPECT_EQ(original.size(), 0);
    
    // Присваивание перемещением
    Stack<int, std::pmr::polymorphic_allocator<int>> moveAssigned(0, &pool);
    moveAssigned = std::move(moved);
    EXPECT_EQ(moveAssigned.size(), 3);
    EXPECT_EQ(moved.size(), 0);
}

// Тест 4: Итераторы стека
TEST(StackTest, StackIterators) {
    FixedCustomMemoryResource pool(1024);
    Stack<int, std::pmr::polymorphic_allocator<int>> stack({1, 2, 3, 4, 5}, &pool);
    
    // Прямые итераторы
    std::vector<int> forward;
    for (auto it = stack.begin(); it != stack.end(); ++it) {
        forward.push_back(*it);
    }
    EXPECT_EQ(forward, std::vector<int>({1, 2, 3, 4, 5}));
    
    // Обратные итераторы
    std::vector<int> reverse;
    for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
        reverse.push_back(*it);
    }
    EXPECT_EQ(reverse, std::vector<int>({5, 4, 3, 2, 1}));
    
    // Константные итераторы
    const auto& constStack = stack;
    std::vector<int> constForward;
    for (auto it = constStack.begin(); it != constStack.end(); ++it) {
        constForward.push_back(*it);
    }
    EXPECT_EQ(constForward, std::vector<int>({1, 2, 3, 4, 5}));
}

// Тест 5: Алгоритмы STL со стеком
TEST(StackTest, StackWithSTLAlgorithms) {
    FixedCustomMemoryResource pool(2048);
    Stack<int, std::pmr::polymorphic_allocator<int>> stack({5, 3, 1, 4, 2}, &pool);
    
    // std::sort
    std::sort(stack.begin(), stack.end());
    EXPECT_TRUE(std::is_sorted(stack.begin(), stack.end()));
    
    // Проверяем сортировку
    std::vector<int> sorted;
    for (auto& elem : stack) {
        sorted.push_back(elem);
    }
    EXPECT_EQ(sorted, std::vector<int>({1, 2, 3, 4, 5}));
    
    // std::find
    auto it = std::find(stack.begin(), stack.end(), 3);
    EXPECT_NE(it, stack.end());
    EXPECT_EQ(*it, 3);
    
    // std::count
    int count = std::count(stack.begin(), stack.end(), 3);
    EXPECT_EQ(count, 1);
}

// Тест 6: Изменение размера стека
TEST(StackTest, StackResize) {
    FixedCustomMemoryResource pool(1024);
    Stack<int, std::pmr::polymorphic_allocator<int>> stack(0, &pool);
    
    EXPECT_EQ(stack.size(), 0);
    
    stack.resize(5);
    EXPECT_EQ(stack.size(), 5);
    
    stack.resize(2);
    EXPECT_EQ(stack.size(), 2);
    
    stack.resize(10);
    EXPECT_EQ(stack.size(), 10);
}

// Тест 7: Работа с аллокатором ограниченной памяти
TEST(StackTest, StackWithLimitedMemory) {
    FixedCustomMemoryResource pool(128); // Очень маленький пул
    Stack<int, std::pmr::polymorphic_allocator<int>> stack(0, &pool);
    
    // Добавляем элементы до заполнения пула
    for (int i = 0; i < 10; ++i) {
        stack.push(i);
    }
    
    EXPECT_EQ(stack.size(), 10);
    
    // Очищаем и добавляем снова
    stack.clear();
    EXPECT_TRUE(stack.size() == 0);
    
    for (int i = 0; i < 5; ++i) {
        stack.push(i * 2);
    }
    
    EXPECT_EQ(stack.size(), 5);
    EXPECT_EQ(stack.front(), 8); // 4 * 2
}


// Тест 9: Стек с разными типами данных
TEST(StackTest, StackWithDifferentTypes) {
    FixedCustomMemoryResource pool(2048);
    
    // Структуры
    {
        struct Point {
            int x, y;
            Point(int x = 0, int y = 0) : x(x), y(y) {}
        };
        
        Stack<Point, std::pmr::polymorphic_allocator<Point>> pointStack(0, &pool);
        pointStack.push(Point(1, 2));
        pointStack.push(Point(3, 4));
        
        EXPECT_EQ(pointStack.size(), 2);
        EXPECT_EQ((pointStack.front()).x, 3);
    }
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}